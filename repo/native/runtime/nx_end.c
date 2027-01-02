/* The Switch: the program's end, back to the Homebrew Menu (2027-01-01, the user: "a setting in the setting menu that
 * says Return to Homebrew Menu").
 *
 * The homebrew loader (nx-hbloader) starts hbmenu.nro when a program returns to it, in the same process: it unmaps the
 * program's code and loads the next one over its heap. So nothing of this one may be left: a thread still running would
 * run from memory that is gone, and a page still lent out (a thread's stack, the 3DS's memory, the graphics driver's
 * buffers) stops the loader with an error screen. Closed to the HOME menu instead, a program may leave all of that.
 *
 * The program's threads were never made to end: the game's, the GX worker, the shader compiler, the sound, the log's
 * writer and the driver's wait for work for ever. Nearly all of their waits and sleeps end in four functions of libnx,
 * which the linker sends here (--wrap: CMakeLists.txt). Once the end has begun, a thread that comes to one of them, or
 * is woken in it, ends there. Then the mappings are undone, the graphics service is closed (the system gives the
 * driver's memory back, as when a program is closed), and the heap is looked through page by page. Only when nothing is
 * left does it return to the loader; else, or when it takes too long, the program is closed to the HOME menu (nx.c
 * nx_home), and the log says what was left. */
#include "nx.h"
#include <malloc.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <switch.h>
#include <sys/lock.h>
#include <unistd.h>

struct __pthread_t;   /* (libnx's: its Thread first) */
extern void __libnx_free(void *p);
extern void __appExit(void);
extern void NX_NORETURN __nx_exit(Result rc, LoaderReturnFn retaddr);

/* ---- the threads ---- */

typedef struct { Thread *t; _COND_T *cond; int used, detached, joined; } Slot;
#define SLOTS 256
static Slot g_slots[SLOTS];
static Mutex g_slots_lock;
static int g_unlisted;      /* threads there was no slot for */
static int g_ending;
static __thread Slot *t_slot;   /* (the main thread has none: it goes on) */
#define ENDING() __builtin_expect(__atomic_load_n(&g_ending, __ATOMIC_SEQ_CST), 0)

static int slot_close(Slot *s);
static Slot *slot_new(void) {
    Slot *s = NULL;
    mutexLock(&g_slots_lock);
    for (int pass = 0; pass < 2 && !s; pass++) {
        for (int i = 0; i < SLOTS && !s; i++) if (!g_slots[i].used) { s = &g_slots[i]; memset(s, 0, sizeof *s); s->used = 1; }
        for (int i = 0; i < SLOTS && !s; i++) if (g_slots[i].detached) slot_close(&g_slots[i]);   /* (all taken: those of ended threads, before the reaper comes) */
    }
    if (!s) g_unlisted++;
    mutexUnlock(&g_slots_lock);
    return s;
}
static Slot *slot_of(const void *t) {   /* (under the lock) */
    for (int i = 0; i < SLOTS; i++) if (g_slots[i].used && g_slots[i].t == t) return &g_slots[i];
    return NULL;
}
static void NX_NORETURN leave(void) { nx_gl_leave(); threadExit(); __builtin_unreachable(); }
void nl_nx_thread_point(void) { if (ENDING() && t_slot) leave(); }

extern void __real_svcSleepThread(s64 ns);
void __wrap_svcSleepThread(s64 ns) {
    if (!t_slot) { __real_svcSleepThread(ns); return; }
    const s64 piece = 100000000;
    if (ENDING()) leave();
    if (ns > piece) {   /* (a sleep cannot be ended from outside: in pieces) */
        const u64 until = armGetSystemTick() + armNsToTicks((u64)ns);
        for (;;) {
            const u64 now = armGetSystemTick();
            if (now >= until) break;
            const u64 rest = armTicksToNs(until - now);
            __real_svcSleepThread(rest > (u64)piece ? piece : (s64)rest);
            if (ENDING()) leave();
        }
        return;
    }
    __real_svcSleepThread(ns);
    if (ENDING()) leave();
}
extern int __real___syscall_cond_wait(_COND_T *cond, _LOCK_T *lock, uint64_t timeout_ns);
int __wrap___syscall_cond_wait(_COND_T *cond, _LOCK_T *lock, uint64_t timeout_ns) {
    Slot *s = t_slot;
    if (!s) return __real___syscall_cond_wait(cond, lock, timeout_ns);
    __atomic_store_n(&s->cond, cond, __ATOMIC_SEQ_CST);   /* (before the look at g_ending: one of the two sees the other) */
    const int r = ENDING() ? 0 : __real___syscall_cond_wait(cond, lock, timeout_ns);
    __atomic_store_n(&s->cond, NULL, __ATOMIC_SEQ_CST);
    if (ENDING()) { mutexUnlock(lock); leave(); }
    return r;
}
extern int __real___syscall_cond_wait_recursive(_COND_T *cond, _LOCK_RECURSIVE_T *lock, uint64_t timeout_ns);
int __wrap___syscall_cond_wait_recursive(_COND_T *cond, _LOCK_RECURSIVE_T *lock, uint64_t timeout_ns) {
    Slot *s = t_slot;
    if (!s) return __real___syscall_cond_wait_recursive(cond, lock, timeout_ns);
    __atomic_store_n(&s->cond, cond, __ATOMIC_SEQ_CST);
    const int r = ENDING() ? 0 : __real___syscall_cond_wait_recursive(cond, lock, timeout_ns);
    __atomic_store_n(&s->cond, NULL, __ATOMIC_SEQ_CST);
    if (ENDING()) { while (lock->counter) __libc_lock_release_recursive(lock); leave(); }
    return r;
}

typedef struct { void *(*fn)(void *); void *arg; Slot *slot; } Start;
static void *slot_main(void *p) {
    const Start s = *(Start *)p;
    free(p);
    if (s.slot) __atomic_store_n(&s.slot->t, threadGetSelf(), __ATOMIC_SEQ_CST);
    t_slot = s.slot;
    return s.fn(s.arg);
}
extern int __real___syscall_thread_create(struct __pthread_t **thread, void *(*func)(void *), void *arg, void *stack_addr, size_t stack_size);
int __wrap___syscall_thread_create(struct __pthread_t **thread, void *(*func)(void *), void *arg, void *stack_addr, size_t stack_size) {
    Start *s = malloc(sizeof *s);
    if (!s) return 12 /* ENOMEM */;
    s->fn = func; s->arg = arg; s->slot = slot_new();
    Slot *const slot = s->slot;
    const int r = __real___syscall_thread_create(thread, slot_main, s, stack_addr, stack_size);
    if (r) { if (slot) slot->used = 0; free(s); }
    else if (slot) __atomic_store_n(&slot->t, (Thread *)*thread, __ATOMIC_SEQ_CST);   /* (both write the same: whichever is first) */
    return r;
}
extern void *__real___syscall_thread_join(struct __pthread_t *thread);
void *__wrap___syscall_thread_join(struct __pthread_t *thread) {
    mutexLock(&g_slots_lock);
    Slot *s = slot_of(thread); if (s) s->joined = 1;   /* (its joiner closes it, not the end) */
    mutexUnlock(&g_slots_lock);
    void *r = __real___syscall_thread_join(thread);
    if (s) __atomic_store_n(&s->used, 0, __ATOMIC_SEQ_CST);
    return r;
}

/* (under the lock) a thread that has ended: its stack unmapped, its handle and its memory given back, as libnx's join does */
static int slot_close(Slot *s) {
    if (!s->t || R_FAILED(waitSingleHandle(s->t->handle, 0))) return 0;
    if (R_FAILED(threadClose(s->t))) return 0;
    __libnx_free(s->t);
    s->used = 0;
    return 1;
}
/* pthread_detach: libnx has none (newlib's then returns ENOSYS, and std::thread::detach throws: the program ended at the
   first detached thread, 3DNewLand's font scan). A thread of its own looks at the detached ones every 250 ms and closes
   those that have ended */
static Thread g_reaper; static int g_reaper_on;
static void reaper(void *arg) {
    (void)arg;
    while (!ENDING()) {
        __real_svcSleepThread(250000000LL);
        mutexLock(&g_slots_lock);
        for (int i = 0; i < SLOTS; i++) if (g_slots[i].used && g_slots[i].detached) slot_close(&g_slots[i]);
        mutexUnlock(&g_slots_lock);
    }
}
int __syscall_thread_detach(struct __pthread_t *t) {
    mutexLock(&g_slots_lock);
    if (!g_reaper_on && R_SUCCEEDED(threadCreate(&g_reaper, reaper, NULL, NULL, 0x4000, 0x2C, -2))) {
        g_reaper_on = R_SUCCEEDED(threadStart(&g_reaper));
        if (!g_reaper_on) threadClose(&g_reaper);
    }
    Slot *s = slot_of(t); if (s) s->detached = 1;   /* (without a slot it stays: its memory not freed) */
    mutexUnlock(&g_slots_lock);
    return 0;
}

/* ---- the end ---- */

static s32 g_main_prio = -1, g_main_core; static u64 g_main_mask;
static s64 g_threads_before = -1;
/* the threads the system counts for this process's limit (an application's own); -1 when it does not say */
#ifdef __SWITCH2__
static s64 thread_count(void) { return -1; }   /* (a program may not ask there: the call would end it) */
extern void __nx_gpu_exit(void);
extern void __nx_win_exit(void);
extern void NX_NORETURN __libnx_exit(int rc);
static u32 g_heap_type = MemType_Heap, g_heap_perm = Perm_Rw;   /* (the heap's pages as they were at the start) */
#else
static s64 thread_count(void) {
    u64 h = 0; s64 n = -1;
    if (!envIsSyscallHinted(0x31) || R_FAILED(svcGetInfo(&h, InfoType_ResourceLimit, INVALID_HANDLE, 0)) || !h) return -1;
    if (R_FAILED(svcGetResourceLimitCurrentValue(&n, (Handle)h, LimitableResource_Threads))) n = -1;
    svcCloseHandle((Handle)h);
    return n;
}
#endif
void nx_end_start(void) {
    if (R_FAILED(svcGetThreadPriority(&g_main_prio, CUR_THREAD_HANDLE))) g_main_prio = -1;
    if (R_FAILED(svcGetThreadCoreMask(&g_main_core, &g_main_mask, CUR_THREAD_HANDLE))) g_main_mask = 0;
    g_threads_before = thread_count();
#ifdef __SWITCH2__
    MemoryInfo mi = { 0 }; u32 page;
    if (envHasHeapOverride() && R_SUCCEEDED(svcQueryMemory(&mi, &page, (u64)(uintptr_t)envGetHeapOverrideAddr()))) { g_heap_type = mi.type & 0xff; g_heap_perm = mi.perm; }
#endif
}

/* A line in the log without stderr, whose lock a thread may have taken with it */
static void say(const char *fmt, ...) {
    char line[400]; va_list ap; va_start(ap, fmt);
    int n = snprintf(line, sizeof line, "[end] ");
    n += vsnprintf(line + n, sizeof line - (size_t)n - 1, fmt, ap); va_end(ap);
    if (n > (int)sizeof line - 2) n = (int)sizeof line - 2;
    line[n++] = '\n';
    nx_log_line(line, (size_t)n);
}

static Thread g_guard; static int g_guard_off; static const char *g_at = "";
static void guard(void *arg) {   /* the HOME menu after all when a step waits for ever */
    (void)arg;
    for (int i = 0; i < 200; i++) { if (__atomic_load_n(&g_guard_off, __ATOMIC_SEQ_CST)) return; __real_svcSleepThread(50000000LL); }
    say("no end to it after 10 s (%s): closed, to the HOME menu", __atomic_load_n(&g_at, __ATOMIC_SEQ_CST));
    nx_home();
}
static void guard_end(void) { __atomic_store_n(&g_guard_off, 1, __ATOMIC_SEQ_CST); threadWaitForExit(&g_guard); threadClose(&g_guard); }
static void at(const char *what) { __atomic_store_n(&g_at, what, __ATOMIC_SEQ_CST); }

static int threads_end(void) {
    const u64 t0 = armGetSystemTick(); int ended = 0;
    __atomic_store_n(&g_ending, 1, __ATOMIC_SEQ_CST);
    for (;;) {
        int left = 0;
        mutexLock(&g_slots_lock);
        for (int i = 0; i < SLOTS; i++) {
            Slot *s = &g_slots[i];
            if (!__atomic_load_n(&s->used, __ATOMIC_SEQ_CST)) continue;
            if (!s->joined && slot_close(s)) { ended++; continue; }
            left++;
            _COND_T *c = __atomic_load_n(&s->cond, __ATOMIC_SEQ_CST);
            if (c) condvarWakeAll(c);
        }
        mutexUnlock(&g_slots_lock);
        if (!left) break;
        if (armTicksToNs(armGetSystemTick() - t0) > 5000000000ull) {
            for (int i = 0; i < SLOTS; i++) {
                Slot *s = &g_slots[i];
                if (!s->used || !s->t) continue;
                ThreadContext c; memset(&c, 0, sizeof c); char pc[96] = "?", lr[96] = "?";
                if (R_SUCCEEDED(threadPause(s->t))) {
                    if (R_SUCCEEDED(threadDumpContext(&c, s->t))) { nl_nx_where((uintptr_t)c.pc.x, pc, sizeof pc); nl_nx_where((uintptr_t)c.lr, lr, sizeof lr); }
                    threadResume(s->t);
                }
                say("a thread did not end: at %s, called from %s", pc, lr);
            }
            return -1;
        }
        __real_svcSleepThread(2000000LL);
    }
    if (g_reaper_on) { threadWaitForExit(&g_reaper); threadClose(&g_reaper); g_reaper_on = 0; }
    say("%d threads ended in %u ms", ended, (unsigned)(armTicksToNs(armGetSystemTick() - t0) / 1000000));
    return g_unlisted ? (say("%d threads were never listed", g_unlisted), -1) : 0;
}

/* whether every page from lo to hi is plain memory again, with nothing else holding it (what was only uncached for the
   GPU is made plain here: the loader's mapping and unmapping take neither); the heap's (heap), or this program's own image */
static int plain(u64 lo, u64 hi, int heap, int tell) {
    int bad = 0;
    for (u64 a = lo; a < hi;) {
        MemoryInfo mi = { 0 }; u32 page;
        if (R_FAILED(svcQueryMemory(&mi, &page, a)) || !mi.size) return 0;
        const u64 from = mi.addr > lo ? mi.addr : lo, to = mi.addr + mi.size < hi ? mi.addr + mi.size : hi;
        /* (as the system's own checks: unmapping the image minds every attribute but "permission locked", using the heap all) */
        int held = mi.device_refcount || mi.ipc_refcount || (mi.attr & ~(MemAttr_IsUncached | (heap ? 0 : MemAttr_IsPermissionLocked)));
#ifdef __SWITCH2__
        if (heap) held = held || (mi.type & 0xff) != g_heap_type || mi.perm != g_heap_perm;
#else
        if (heap) held = held || (mi.type & 0xff) != MemType_Heap || mi.perm != Perm_Rw;
#endif
        if (!held && mi.attr & MemAttr_IsUncached) held = R_FAILED(svcSetMemoryAttribute((void *)from, to - from, MemAttr_IsUncached, 0));
        if (held && bad++ < 6 && tell)
            say("still held: %llx, %llu KiB (kind %x, attributes %x, access %x, the GPU's %u, the system's %u)", (unsigned long long)from,
                (unsigned long long)((to - from) >> 10), mi.type & 0xff, mi.attr, mi.perm, mi.device_refcount, mi.ipc_refcount);
        a = to;
    }
    if (bad > 6 && tell) say("and %d more places", bad - 6);
    return !bad;
}

/* Back to the loader. Returns only when that cannot be done (the caller ends the process) */
void nx_to_menu(void) {
#ifdef __SWITCH2__
    if (!envGetExitFuncPtr()) { say("not started by the homebrew loader: to the HOME menu"); return; }
    const u64 t0 = armGetSystemTick(), lo = envHasHeapOverride() ? (u64)(uintptr_t)envGetHeapOverrideAddr() : 0, hi = lo ? lo + envGetHeapOverrideSize() : 0;
#else
    if (!envGetExitFuncPtr() || !envHasHeapOverride()) { say("not started by the homebrew loader: to the HOME menu"); return; }
    const u64 t0 = armGetSystemTick(), lo = (u64)(uintptr_t)envGetHeapOverrideAddr(), hi = lo + envGetHeapOverrideSize();
#endif
    if (R_FAILED(threadCreate(&g_guard, guard, NULL, NULL, 0x4000, 0x2C, -2))) return;
    if (R_FAILED(threadStart(&g_guard))) return;
    at("the sound"); { extern void dsp_device_close(void); dsp_device_close(); }
    at("the GPU's last work"); nx_gl_finish();
    at("the threads"); if (threads_end()) return;
    at("the 3DS's memory and its code"); if (nx_unmap_all()) return;
#ifdef __SWITCH2__
    at("the graphics driver"); __nx_gpu_exit();   /* (what the program's end does, before the look through the heap; then once more, with nothing left to do) */
    at("the picture"); __nx_win_exit();
#else
    at("the picture"); nwindowClose(nwindowGetDefault());
    at("the graphics service"); for (int i = 0; i < 64; i++) nvExit();   /* (counted: one for each nvInitialize; more do nothing) */
#endif
    /* The guard first: its own stack is memory of the heap, lent out for as long as it runs, so the look through the heap
       found that and nothing else, every time (2027-01-01, opening-8: closed to the HOME menu). What follows waits for nothing
       without an end of its own. */
    guard_end();
    u64 image_lo, image_hi; nx_image(&image_lo, &image_hi);
    int ok = 0; s64 now = -1;   /* (the system gives the driver's memory back, and counts an ended thread out, in its own time) */
    for (int i = 0; i < 150 && !ok; i++) {
        if (i) __real_svcSleepThread(20000000LL);
        now = thread_count();
        ok = !(now >= 0 && g_threads_before >= 0 && now > g_threads_before) && plain(lo, hi, 1, 0) && plain(image_lo, image_hi, 0, 0);
    }
    if (!ok) {
        plain(lo, hi, 1, 1); plain(image_lo, image_hi, 0, 1);
        say("not back to the Homebrew Menu: %lld threads, %lld at the start", (long long)now, (long long)g_threads_before);
        return;
    }
    say("nothing left (%lld threads, %lld at the start; %llu MiB looked through) after %u ms: back to the Homebrew Menu", (long long)now,
        (long long)g_threads_before, (unsigned long long)((hi - lo) >> 20), (unsigned)(armTicksToNs(armGetSystemTick() - t0) / 1000000));
    nx_services_close();
    nx_files_close();   /* (the log too: a file left open for writing stays locked for the next program) */
    if (g_main_mask) svcSetThreadCoreMask(CUR_THREAD_HANDLE, g_main_core, (u32)g_main_mask);
    if (g_main_prio >= 0) svcSetThreadPriority(CUR_THREAD_HANDLE, (u32)g_main_prio);
#ifdef __SWITCH2__
    __libnx_exit(0);   /* (the services closed, the exited threads let go of, then the loader) */
#else
    __appExit();
    __nx_exit(0, envGetExitFuncPtr());
#endif
}
