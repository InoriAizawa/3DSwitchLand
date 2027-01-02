/* The Switch's side of the program (nx.h). */
#include "nx.h"
#include "android.h"
#include "log.h"
#include <switch.h>
#ifdef NL_OPENGL
#include <EGL/egl.h>
#endif
#ifdef __SWITCH2__
#include "nx2.h"
#include <kaihen.h>
#include <switch2/memory/heap.h>
#endif
#include <SDL.h>
#include <elf.h>
#include <errno.h>
#include <pthread.h>
#include <stdalign.h>
#include <stdarg.h>
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>
#include <sys/iosupport.h>
#include <sys/stat.h>
#include <unistd.h>
#include <arpa/inet.h>
#include "dlfcn.h"

/* This .nro's image: from its code's first page to the end of the code and data mappings after it (asked of the kernel:
   the linker script's __start__ is an absolute symbol, 0 in a position-independent program) */
static uintptr_t g_image_lo, g_image_hi;
static void image_range(void) {
    if (g_image_lo) return;
    MemoryInfo mi; u32 pi;
    if (R_FAILED(svcQueryMemory(&mi, &pi, (u64)(uintptr_t)&image_range))) return;
    g_image_lo = (uintptr_t)mi.addr;
    uintptr_t at = (uintptr_t)(mi.addr + mi.size);
    while (R_SUCCEEDED(svcQueryMemory(&mi, &pi, at)) && (mi.type & 0xff) != MemType_Unmapped && mi.size) at = (uintptr_t)(mi.addr + mi.size);
    g_image_hi = at;
}

/* Threads as other systems run them. Horizon gives a core to the highest priority thread ready for it and, among threads
   of the same priority, to each in turn only when the one running waits or yields; only priority 59 is rotated by the
   kernel, every 10 ms. The runtime's threads (the game's ~19, the GX worker, the log's writer, the watchdog) were
   written for systems that share a core among busy threads, so a thread waiting in a loop for another on its core held
   it forever (the main thread and the log's writer on core 0: the log stopped, as if every thread had). So each runs at
   59, the main thread too (nl_nx_start), may run on any of the program's cores, and starts on the next in turn (core 0
   last: the main thread's). The linker sends pthread_create here (--wrap=pthread_create). */
#define NX_THREAD_PRIO 59
#ifdef __SWITCH2__
#define NX_MIN_STACK (8u << 20)   /* (as on Linux: Vulkan's driver compiles shaders on the thread that asks for them) */
#else
#define NX_MIN_STACK (1u << 20)
#endif
typedef struct { void *(*fn)(void *); void *arg; s32 prio; s32 core; } NxStart;
static u64 g_core_mask;
static unsigned g_next_core = 1;
static void core_mask_init(void) {
    if (g_core_mask) return;
    u64 mask = 0;
    if (R_SUCCEEDED(svcGetInfo(&mask, InfoType_CoreMask, CUR_PROCESS_HANDLE, 0))) 
#ifdef __SWITCH2__
        g_core_mask = mask & 0xff;   /* (six: the other two are the system's, and not in it) */
#else
        g_core_mask = mask & 0x7;   /* (core 3: the system's) */
#endif
    if (!g_core_mask) g_core_mask = 1;
}
#ifdef __SWITCH2__
int nl_nx_cores(void) { core_mask_init(); return __builtin_popcountll(g_core_mask); }
#else
int nl_nx_cores(void) { return 3; }
#endif
/* ---- the start ---- */

static char g_nro[768];    /* this .nro's path, for the next start */
static char g_root[768];   /* the folder holding it (and user/) */

/* The default folder when the loader names no .nro (an emulator's start) */
#define NX_DEFAULT_ROOT "sdmc:/switch/3dnewland"
#define NX_NRO_NAME "3dnewland.nro"

static int g_nxlink = -1;

void nl_nx_start(int *argc, char ***argv) {
    if (__nxlink_host.s_addr && R_SUCCEEDED(socketInitializeDefault())) g_nxlink = nxlinkStdio();
    romfsInit();   /* the .nro's own files: sysdata/ (the open-source system archives, sysdata.c, SDL's base path) */
    nx_end_start();   /* (what the loader gave, for the way back to it: nx_end.c) */
    core_mask_init();   /* the main thread as the others (__wrap_pthread_create): priority 59, any core, core 0 first */
    svcSetThreadPriority(CUR_THREAD_HANDLE, NX_THREAD_PRIO);
    svcSetThreadCoreMask(CUR_THREAD_HANDLE, 0, (u32)g_core_mask);
    const char *a0 = *argc > 0 && (*argv)[0] ? (*argv)[0] : "";
    if (!strncmp(a0, "sdmc:/", 6) && strlen(a0) < sizeof g_nro) {
        snprintf(g_nro, sizeof g_nro, "%s", a0);
        snprintf(g_root, sizeof g_root, "%s", a0);
        char *slash = strrchr(g_root, '/');
        if (slash && slash > g_root + 5) *slash = 0;
    } else {
        snprintf(g_root, sizeof g_root, "%s", NX_DEFAULT_ROOT);
        snprintf(g_nro, sizeof g_nro, "%s/%s", NX_DEFAULT_ROOT, NX_NRO_NAME);
    }
    mkdir(g_root, 0777);
    if (chdir(g_root)) fprintf(stderr, "native: could not enter %s\n", g_root);
    setenv("MESA_SHADER_CACHE_DIR", "user/shaders", 0);   /* (tools/mesa.sh's driver keeps its finished shaders there; devkitPro's does not ask) */
    if (*argc < 1) {   /* a loader that gives not even the program's name (an emulator) */
        static char *only[2]; only[0] = g_nro; only[1] = NULL; *argc = 1; *argv = only;
    }
    /* user/switch-args.txt: a start's arguments, when the loader gave none (an emulator, a test) */
    if (*argc <= 1) {
        FILE *f = fopen("user/switch-args.txt", "r");
        if (f) {
            static char *args[64]; static char lines[64][1024]; int n = 0;
            args[n++] = g_nro;
            while (n < 63 && fgets(lines[n], sizeof lines[n], f)) {
                lines[n][strcspn(lines[n], "\r\n")] = 0;
                if (lines[n][0] && lines[n][0] != '#') { args[n] = lines[n]; n++; }
            }
            fclose(f);
            remove("user/switch-args.txt");
            args[n] = NULL;
            *argc = n; *argv = args;
        }
    }
}

const char *nl_android_root(void) { return g_root[0] ? g_root : NX_DEFAULT_ROOT; }
const char *nl_android_phone_root(void) { return nl_android_root(); }
const char *nl_android_root_missing(void) { return ""; }
int nl_android_sd_root(char *out, size_t n) { (void)out; (void)n; return 0; }
int nl_android_set_root(const char *path) { (void)path; return -1; }
const char *nl_android_module(const char *path) { return path; }

#ifdef NL_OPENGL
/* OpenGL's lock (switch/include/nl_gl_lock.h) */
static RMutex g_gl_lock;
/* PWR_NX_LOCKS=1 (a test): how long each place holds it, every 10 s in the log (locks: <ms> <times> <longest ms> <where>) */
static int g_lock_prof = -1;
static __thread int g_lock_depth; static __thread uint64_t g_lock_t0; static __thread uintptr_t g_lock_site;
static struct { uintptr_t site; uint64_t ticks, longest; uint32_t n; } g_lock_sites[256]; static uint64_t g_lock_told;
static void lock_note(uintptr_t site, uint64_t dt) {   /* (under the lock) */
    uint32_t h = (uint32_t)(site >> 2) % 256;
    for (int i = 0; i < 256; i++, h = (h + 1) % 256) if (!g_lock_sites[h].site || g_lock_sites[h].site == site) {
        g_lock_sites[h].site = site; g_lock_sites[h].ticks += dt; g_lock_sites[h].n++; if (dt > g_lock_sites[h].longest) g_lock_sites[h].longest = dt; break; }
    const uint64_t now = armGetSystemTick();
    if (!g_lock_told) g_lock_told = now;
    if (armTicksToNs(now - g_lock_told) < 10000000000ull) return;
    g_lock_told = now;
    fprintf(stderr, "locks: ---- the last 10 s\n");
    for (int i = 0; i < 256; i++) if (g_lock_sites[i].site && armTicksToNs(g_lock_sites[i].ticks) >= 20000000ull) {
        char at[96]; nl_nx_where(g_lock_sites[i].site, at, sizeof at);
        fprintf(stderr, "locks: %.1f %u %.2f %s\n", armTicksToNs(g_lock_sites[i].ticks) / 1e6, g_lock_sites[i].n, armTicksToNs(g_lock_sites[i].longest) / 1e6, at);
    }
    memset(g_lock_sites, 0, sizeof g_lock_sites);
}
int nl_gl_lock(void) {
    rmutexLock(&g_gl_lock);
    if (g_lock_prof < 0) g_lock_prof = getenv("PWR_NX_LOCKS") != NULL;
    if (g_lock_prof && !g_lock_depth++) { g_lock_t0 = armGetSystemTick(); g_lock_site = (uintptr_t)__builtin_return_address(0); }
    return 1;
}
void nl_gl_unlock(const int *held) {
    (void)held;
    if (g_lock_prof > 0 && !--g_lock_depth) lock_note(g_lock_site, armGetSystemTick() - g_lock_t0);
    rmutexUnlock(&g_gl_lock);
}

/* OpenGL contexts that share their textures, buffers, programs and fences. devkitPro's EGL for Mesa 20.1 takes
   eglCreateContext's share_context and then makes every context alone (switch_create_context gives Mesa's state tracker
   no context to share with), so the GX worker's picture did not exist in the presenter's context: a black screen. Mesa's
   own function below it does share: between nl_nx_gl_share(1) and (0), it is given the last context made. */
static uint64_t g_gl_last, g_gl_share;
void nl_nx_gl_share(int on) { g_gl_share = on ? g_gl_last : 0; }
uint64_t __real_st_create_context(uint64_t api, uint64_t pipe, uint64_t visual, uint64_t share, uint64_t options, uint64_t no_error);
uint64_t __wrap_st_create_context(uint64_t api, uint64_t pipe, uint64_t visual, uint64_t share, uint64_t options, uint64_t no_error) {
    return g_gl_last = __real_st_create_context(api, pipe, visual, share ? share : g_gl_share, options, no_error);
}

/* The driver's lists of the buffers its compute shaders use (Mesa 20.1's nouveau, a libdrm "bufctx" for each context). With
   several contexts, each switch between them (the presenter's and the GX worker's: twice a picture) has everything bound
   noted again, and nothing takes the first note away while the same buffer and texture stay bound, as the read-backs'
   shader's do (pica_gl.c cs_read): the list grew by a note each picture, all of it gone through at every dispatch and
   every flush, and a Switch's GX thread took 1 ms more a picture each minute, 11 after 12 (2026-12-29). What the list has
   last noted in a place is not noted there again. PWR_NX_BUFCTX_AS_IT_IS=1: as before */
#define CP_BINS 56   /* (nvc0_context.h NVC0_BIND_CP_COUNT: the compute list; the others have other counts) */
static struct { void *ctx; struct { void *bo, *ref; uint32_t flags; } at[CP_BINS]; } g_cp_lists[8];
static int cp_list(const void *ctx) { for (int i = 0; i < 8; i++) if (g_cp_lists[i].ctx == ctx) return i; return -1; }
int __real_nouveau_bufctx_new(void *client, int bins, void **out);
int __wrap_nouveau_bufctx_new(void *client, int bins, void **out) {
    const int r = __real_nouveau_bufctx_new(client, bins, out);
    if (!r && bins == CP_BINS && !getenv("PWR_NX_BUFCTX_AS_IT_IS")) {
        const int i = cp_list(NULL);
        if (i >= 0) { memset(&g_cp_lists[i], 0, sizeof g_cp_lists[i]); g_cp_lists[i].ctx = *out; }
    }
    return r;
}
void __real_nouveau_bufctx_del(void **ctx);
void __wrap_nouveau_bufctx_del(void **ctx) {
    const int i = *ctx ? cp_list(*ctx) : -1;
    if (i >= 0) memset(&g_cp_lists[i], 0, sizeof g_cp_lists[i]);
    __real_nouveau_bufctx_del(ctx);
}
void __real_nouveau_bufctx_reset(void *ctx, int bin);
void __wrap_nouveau_bufctx_reset(void *ctx, int bin) {
    const int i = cp_list(ctx);
    if (i >= 0 && bin >= 0 && bin < CP_BINS) g_cp_lists[i].at[bin].ref = NULL;
    __real_nouveau_bufctx_reset(ctx, bin);
}
void *__real_nouveau_bufctx_refn(void *ctx, int bin, void *bo, uint32_t flags);
void *__wrap_nouveau_bufctx_refn(void *ctx, int bin, void *bo, uint32_t flags) {
    const int i = cp_list(ctx);
    if (i < 0 || bin < 0 || bin >= CP_BINS) return __real_nouveau_bufctx_refn(ctx, bin, bo, flags);
    if (g_cp_lists[i].at[bin].ref && g_cp_lists[i].at[bin].bo == bo && g_cp_lists[i].at[bin].flags == flags) return g_cp_lists[i].at[bin].ref;
    void *ref = __real_nouveau_bufctx_refn(ctx, bin, bo, flags);
    g_cp_lists[i].at[bin].bo = bo; g_cp_lists[i].at[bin].flags = flags; g_cp_lists[i].at[bin].ref = ref;
    return ref;
}

#endif   /* NL_OPENGL */

/* std::filesystem's copies give the copy the first file's permissions; the SD card has none, and the C library's "not
   implemented" made each copy fail (the saves' backups and imports). Nothing to do, then. (--wrap=fchmod, chmod) */
int __wrap_fchmod(int fd, mode_t mode) { (void)fd; (void)mode; return 0; }
int __wrap_chmod(const char *path, mode_t mode) { (void)path; (void)mode; return 0; }

/* rename over a file that is there, as the rest of the program takes it (the game's saves, the settings: written beside
   the old file, then put in its place): Horizon refuses it, and every save after the first failed. The old file is kept
   under another name until the new one is in its place, and put back when that fails. (--wrap=rename: std::filesystem's
   comes here too) */
int __real_rename(const char *from, const char *to);
int __wrap_rename(const char *from, const char *to) {
    if (!__real_rename(from, to)) return 0;
    const int why = errno;
    struct stat a, b; char old[1100];
    if (!strcmp(from, to) || stat(from, &a) || stat(to, &b) || !S_ISREG(a.st_mode) || !S_ISREG(b.st_mode) ||
        snprintf(old, sizeof old, "%s.old~", to) >= (int)sizeof old) { errno = why; return -1; }
    remove(old);
    if (__real_rename(to, old)) { errno = why; return -1; }
    if (__real_rename(from, to)) { const int e = errno; __real_rename(old, to); errno = e; return -1; }
    remove(old);
    return 0;
}

/* The launcher's Play: the game's arguments, kept until the launcher has closed (main.c then runs the game) */
static char **g_play_argv; static int g_play_argc;
void nl_nx_play(int argc, const char *const *argv) {
    char **a = calloc((size_t)argc + 1, sizeof *a);
    if (!a) return;
    for (int i = 0; i < argc; i++) a[i] = strdup(argv[i]);
    g_play_argv = a; g_play_argc = argc;
}
int nl_nx_play_args(int *argc, char ***argv) {
    if (!g_play_argv) return 0;
    *argc = g_play_argc; *argv = g_play_argv; g_play_argv = NULL;
    return 1;
}

/* The next start: the homebrew loader runs this .nro again once this one has ended, with these arguments (one string,
   each argument in double quotes, as the loader splits them). Without a loader that can (an emulator), the program
   just ends. */
void nl_android_relaunch(int argc, const char *const *argv) {
    static char line[8192];
    size_t at = (size_t)snprintf(line, sizeof line, "\"%s\"", g_nro);
    for (int i = 0; i < argc && at < sizeof line; i++) at += (size_t)snprintf(line + at, sizeof line - at, " \"%s\"", argv[i]);
    SDL_Quit();   /* the window, its EGL display and SDL's threads: the loader runs the next start in this process */
    fflush(NULL);
    if (envHasNextLoad()) {
        const Result r = envSetNextLoad(g_nro, line);
        if (R_FAILED(r)) fprintf(stderr, "native: the next start could not be set (0x%x)\n", r);
    } else {
        fprintf(stderr, "native: this loader cannot start the program again (an emulator?): %s\n", line);
    }
    fflush(NULL);
    nl_nx_clocks_restore();
    exit(0);
}

void nl_android_open_url(const char *url) { fprintf(stderr, "launcher: no browser on the Switch (%s)\n", url); }
int nl_android_http(const char *method, const char *url, const char *headers, const char *body_path, const char *out_path) {
    (void)method; (void)url; (void)headers; (void)body_path; (void)out_path;
    return -1;
}
void nl_android_perf_thread(void) {}
void nl_android_perf_guest(int begin) { (void)begin; }
void nl_android_perf_frame(int which, int64_t target_ns, int64_t work_ns) { (void)which; (void)target_ns; (void)work_ns; }

/* ---- clocks ---- */

int nl_nx_docked(void) { return appletGetOperationMode() == AppletOperationMode_Console; }
#ifdef __SWITCH2__
void nl_nx_clocks(void) {}   /* (they are the system's there) */
void nl_nx_clocks_restore(void) {}
#else
static u32 g_cpu_was, g_gpu_was;
static int g_clocks_set;

static int clock_get(PcvModuleId id, PcvModule old_id, u32 *hz) {
    if (hosversionAtLeast(8, 0, 0)) {
        ClkrstSession s;
        if (R_FAILED(clkrstOpenSession(&s, id, 3))) return -1;
        const Result r = clkrstGetClockRate(&s, hz);
        clkrstCloseSession(&s);
        return R_SUCCEEDED(r) ? 0 : -1;
    }
    return R_SUCCEEDED(pcvGetClockRate(old_id, hz)) ? 0 : -1;
}
static int clock_set(PcvModuleId id, PcvModule old_id, u32 hz) {
    if (hosversionAtLeast(8, 0, 0)) {
        ClkrstSession s;
        if (R_FAILED(clkrstOpenSession(&s, id, 3))) return -1;
        const Result r = clkrstSetClockRate(&s, hz);
        clkrstCloseSession(&s);
        return R_SUCCEEDED(r) ? 0 : -1;
    }
    return R_SUCCEEDED(pcvSetClockRate(old_id, hz)) ? 0 : -1;
}

void nl_nx_clocks(void) {   /* (again when that changes: the clocks to go back to at the end stay the first ones) */
    const int clkrst = hosversionAtLeast(8, 0, 0);
    if (R_FAILED(clkrst ? clkrstInitialize() : pcvInitialize())) {
        fprintf(stderr, "native: the clocks cannot be set here (no %s service)\n", clkrst ? "clkrst" : "pcv");
        return;
    }
    const char *mhz = getenv("NL_NX_CPU_MHZ");
    const u32 cpu = (mhz && atoi(mhz) > 0 ? (u32)atoi(mhz) : 1785) * 1000000u;
    const int docked = nl_nx_docked();
    const char *gmhz = getenv("NL_NX_GPU_MHZ");
    const u32 gpu = (gmhz && atoi(gmhz) > 0 ? (u32)atoi(gmhz) : docked ? 768 : 460) * 1000000u;
    if (!g_clocks_set) {
        clock_get(PcvModuleId_CpuBus, PcvModule_CpuBus, &g_cpu_was);
        clock_get(PcvModuleId_GPU, PcvModule_GPU, &g_gpu_was);
    }
    const int a = clock_set(PcvModuleId_CpuBus, PcvModule_CpuBus, cpu), b = clock_set(PcvModuleId_GPU, PcvModule_GPU, gpu);
    u32 cpu_now = 0, gpu_now = 0;
    clock_get(PcvModuleId_CpuBus, PcvModule_CpuBus, &cpu_now);
    clock_get(PcvModuleId_GPU, PcvModule_GPU, &gpu_now);
    g_clocks_set = 1;
    fprintf(stderr, "native: clocks: processor %u MHz (was %u%s), GPU %u MHz (was %u%s), %s\n", cpu_now / 1000000, g_cpu_was / 1000000,
            a ? ", not allowed" : "", gpu_now / 1000000, g_gpu_was / 1000000, b ? ", not allowed" : "", docked ? "docked" : "handheld");
}

void nl_nx_clocks_restore(void) {
    if (!g_clocks_set) return;
    g_clocks_set = 0;
    if (g_cpu_was) clock_set(PcvModuleId_CpuBus, PcvModule_CpuBus, g_cpu_was);
    if (g_gpu_was) clock_set(PcvModuleId_GPU, PcvModule_GPU, g_gpu_was);
}
#endif

void nl_nx_game_end(void) {
    fflush(NULL);
    nl_nx_clocks_restore();
    nx_to_menu();        /* back to the homebrew loader, which starts its menu (nx_end.c); it returns when that cannot be done */
    nx_home();
}
/* Closed to the HOME menu. The system is asked for it, as a program's own "exit" does: one that just ends its process
   (svcExitProcess) is taken for one that crashed. That only when it is not done within 5 s */
void nx_home(void) {
    Service *self = appletGetServiceSession_SelfController();
    if (serviceIsActive(self)) {
        const Result r = serviceDispatch(self, 0);   /* ISelfController's Exit (libnx's _appletSelfExit) */
        if (R_SUCCEEDED(r)) for (int i = 0; i < 50; i++) svcSleepThread(100000000LL);
        char line[120]; const int w = snprintf(line, sizeof line, "[end] the system did not close the program (0x%x): its process ended\n", r);
        nx_log_line(line, (size_t)w);
    }
    svcExitProcess();
}

/* ---- memory ---- */

static uint8_t *g_guest;
#ifdef __SWITCH2__
/* One block of the heap, all of it there from the start: a game has 9 GB on that console, and the system ends a program at an
   address with nothing behind it without a word. The 3DS's whole 4 GiB where there is room, as on a PC; else its first
   1 GiB or 512 MiB, past which the checked accesses answer (dispatch.cpp). */
static uint64_t g_guest_size;
int nl_nx_guest_present(uint32_t addr) { return addr < g_guest_size; }
int nl_nx_guest_commit(uint32_t addr, size_t len) { return (uint64_t)addr + len <= g_guest_size ? 0 : -1; }
uint8_t *nl_nx_guest_memory(size_t *size) {
    static const unsigned mib[] = { 4096, 1024, 512 };
    const u64 room = heapGetFreeSize();
    for (size_t i = 0; i < sizeof mib / sizeof mib[0] && !g_guest; i++) {
        const u64 bytes = (u64)mib[i] << 20;
        if (i + 1 < sizeof mib / sizeof mib[0] && room < bytes + (2048ull << 20)) continue;   /* (2 GiB left for the rest: the pictures, the driver) */
        /* (at most 64 KiB of alignment: libounce's malloc holds all but 128 MiB of the heap in one arena, and looks for a block
           of a greater alignment in the rest only. At 2 MiB the first run on a console had none of the three, 2027-01-01) */
        if ((g_guest = aligned_alloc(0x10000, bytes))) g_guest_size = bytes;
        else fprintf(stderr, "native: %u MiB for the 3DS's memory: not given (%llu MiB free)\n", mib[i], (unsigned long long)(room >> 20));
    }
    *size = g_guest_size;
    if (!g_guest) { fprintf(stderr, "native: no memory for the 3DS's (%llu MiB free)\n", (unsigned long long)(room >> 20)); return NULL; }
    const u64 t0 = armGetSystemTick();
    memset(g_guest, 0, g_guest_size);
    fprintf(stderr, "native: the 3DS's memory at %p: %llu MiB, cleared in %u ms (%llu MiB were free)\n", (void *)g_guest, (unsigned long long)(g_guest_size >> 20),
            (unsigned)(armTicksToNs(armGetSystemTick() - t0) / 1000000), (unsigned long long)(room >> 20));
    return g_guest;
}
/* Memory for the game's code, which the loader maps as such: whole pages the graphics driver has let go of */
static void *plain_heap(size_t bytes) {
    void *passed[8]; int n = 0; void *p = NULL;
    while (n < (int)(sizeof passed / sizeof *passed) && (p = aligned_alloc(0x1000, bytes))) {
        int plain = 1;
        for (u64 at = (u64)(uintptr_t)p, end = at + bytes; at < end && plain; ) {
            MemoryInfo mi = { 0 }; u32 page;
            if (R_FAILED(svcQueryMemory(&mi, &page, at)) || !mi.size) break;
            if (mi.device_refcount || mi.ipc_refcount) plain = 0;
            at = mi.addr + mi.size;
        }
        if (plain) break;
        passed[n++] = p; p = NULL;
    }
    if (!p && n) p = passed[--n];   /* (the loader then says what is wrong with it) */
    while (n) free(passed[--n]);
    return p;
}
#else
#define GUEST_CHUNK 0x10000u   /* committed in 64 KiB pieces, a run of them a mapping */
static uint8_t g_committed[(1u << 16) / 8];   /* a bit per 64 KiB of the 4 GiB */
static pthread_mutex_t g_commit_lock = PTHREAD_MUTEX_INITIALIZER;
static uint64_t g_committed_bytes;
static struct { uint8_t *at; void *src; size_t bytes; } g_maps[512]; static int g_nmaps, g_maps_lost;   /* (undone at the end: nx_unmap_all) */

static int chunk_on(uint32_t c) { return g_committed[c >> 3] >> (c & 7) & 1; }
int nl_nx_guest_present(uint32_t addr) { return chunk_on(addr / GUEST_CHUNK); }
/* This process's own handle, which mapping memory as a program's own needs: the homebrew loader gives it. Without one (an
   emulator starting the .nro itself; the system refuses the "this process" pseudo-handle there) it is had as the loader
   has it: sent through a session of our own, whose other end receives a real one. */
static Handle g_self = INVALID_HANDLE;
static void self_receive(void *arg) {
    Handle session = (Handle)(uintptr_t)arg; s32 which = 0;
    hipcMakeRequestInline(armGetTls());
    if (R_SUCCEEDED(svcReplyAndReceive(&which, &session, 1, INVALID_HANDLE, UINT64_MAX))) {
        const HipcParsedRequest r = hipcParseRequest(armGetTls());
        if (r.meta.num_copy_handles == 1) g_self = r.data.copy_handles[0];
    }
    svcCloseHandle(session);
}
static void self_find(void) {
    if ((g_self = envGetOwnProcessHandle()) != INVALID_HANDLE) return;
    Handle server, client; Thread t;
    if (R_SUCCEEDED(svcCreateSession(&server, &client, 0, 0))) {
        if (R_SUCCEEDED(threadCreate(&t, self_receive, (void *)(uintptr_t)server, NULL, 0x4000, 0x2C, -2))) {
            if (R_SUCCEEDED(threadStart(&t))) {
                hipcMakeRequestInline(armGetTls(), .num_copy_handles = 1).copy_handles[0] = CUR_PROCESS_HANDLE;
                svcSendSyncRequest(client);   /* (fails once the other end is closed: the handle has arrived by then) */
                threadWaitForExit(&t);
            }
            threadClose(&t);
        } else svcCloseHandle(server);
        svcCloseHandle(client);
    }
    fprintf(stderr, "native: the loader gave no handle of this process; %s\n", g_self == INVALID_HANDLE ? "none could be had" : "got one");
    if (g_self == INVALID_HANDLE) g_self = CUR_PROCESS_HANDLE;
}
static Handle own_process(void) {
    static pthread_once_t once = PTHREAD_ONCE_INIT;
    pthread_once(&once, self_find);
    return g_self;
}

/* Memory from the heap that can be mapped as a program's own: whole pages with nothing else holding them. What the
   graphics driver freed may still be marked as the GPU's for a while (svcMapProcessCodeMemory then refuses it, 0xd401):
   such a block is passed over for another, and given back once one is found. */
static void *plain_heap(size_t bytes) {
    void *passed[64]; int n = 0; void *p = NULL;
    while (n < (int)(sizeof passed / sizeof *passed)) {
        if (!(p = aligned_alloc(0x1000, bytes))) break;
        int plain = 1;
        for (u64 at = (u64)(uintptr_t)p, end = at + bytes; at < end && plain; ) {
            MemoryInfo mi = { 0 }; u32 page;
            if (R_FAILED(svcQueryMemory(&mi, &page, at)) || !mi.size) break;
            if (mi.attr || mi.perm != Perm_Rw || mi.device_refcount || mi.ipc_refcount) plain = 0;
            at = mi.addr + mi.size;
        }
        if (plain) break;
        passed[n++] = p; p = NULL;
    }
    if (n) fprintf(stderr, "native: %d block%s of %zu KiB still the graphics driver's passed over%s\n", n, n == 1 ? "" : "s", bytes >> 10, p ? "" : ": none left");
    while (n) free(passed[--n]);
    return p;
}

int nl_nx_guest_commit(uint32_t addr, size_t len) {
    if (!g_guest || !len) return 0;
    const uint64_t end = (uint64_t)addr + len > (1ull << 32) ? (1ull << 32) : (uint64_t)addr + len;
    const uint32_t first = addr / GUEST_CHUNK, last = (uint32_t)((end - 1) / GUEST_CHUNK);
    int r = 0;
    pthread_mutex_lock(&g_commit_lock);
    for (uint32_t c = first; c <= last; ) {
        if (chunk_on(c)) { c++; continue; }
        uint32_t n = 1;
        while (c + n <= last && !chunk_on(c + n)) n++;
        const size_t bytes = (size_t)n * GUEST_CHUNK;
        void *src = plain_heap(bytes);
        Result res = src ? 0 : MAKERESULT(Module_Libnx, LibnxError_OutOfMemory);
        if (src) {
            memset(src, 0, bytes);
            res = svcMapProcessCodeMemory(own_process(), (u64)(uintptr_t)(g_guest + (uint64_t)c * GUEST_CHUNK), (u64)(uintptr_t)src, bytes);
            if (R_SUCCEEDED(res))
                res = svcSetProcessMemoryPermission(own_process(), (u64)(uintptr_t)(g_guest + (uint64_t)c * GUEST_CHUNK), bytes, Perm_Rw);
            else free(src);
        }
        if (R_FAILED(res)) {
            u64 total, used; nl_nx_memory(&total, &used);
            fprintf(stderr, "native: the 3DS's memory at %08x (%u KiB) could not be had (0x%x); %llu of this program's %llu MiB in use\n",
                    c * GUEST_CHUNK, (unsigned)(bytes >> 10), res, (unsigned long long)(used >> 20), (unsigned long long)(total >> 20));
            r = -1;
            break;
        }
        if (g_nmaps < (int)(sizeof g_maps / sizeof g_maps[0])) { g_maps[g_nmaps].at = g_guest + (uint64_t)c * GUEST_CHUNK; g_maps[g_nmaps].src = src; g_maps[g_nmaps++].bytes = bytes; }
        else g_maps_lost++;
        for (uint32_t k = 0; k < n; k++) g_committed[(c + k) >> 3] |= (uint8_t)(1u << ((c + k) & 7));
        rt_pages_there(c * GUEST_CHUNK, bytes);
        g_committed_bytes += bytes;
        if (bytes >= (1u << 20)) fprintf(stderr, "native: the 3DS's memory at %08x: %u MiB (%llu MiB in all)\n", c * GUEST_CHUNK,
                                         (unsigned)(bytes >> 20), (unsigned long long)(g_committed_bytes >> 20));
        c += n;
    }
    pthread_mutex_unlock(&g_commit_lock);
    return r;
}

uint8_t *nl_nx_guest_memory(size_t *size) {
    *size = (size_t)1 << 32;
    virtmemLock();
    uint8_t *base = virtmemFindCodeMemory(*size, 0x10000);
    VirtmemReservation *rv = base ? virtmemAddReservation(base, *size) : NULL;
    virtmemUnlock();
    if (!rv) { fprintf(stderr, "native: no address space for the 3DS's 4 GiB\n"); return NULL; }
    g_guest = base;
    fprintf(stderr, "native: the 3DS's 4 GiB at %p\n", (void *)base);
    /* what the game always has (kernel.h's map; frame interpolation's shadow copies of VRAM, frame_interp.h; the page at 0,
       which a shared memory block not yet placed copies from: kernel.c MapMemoryBlock) */
    static const struct { uint32_t at, size; } fixed[] = {
        { 0x00000000u, 0x00010000u },   /* (the first 64 KiB) */
        { 0x10000000u, 0x00400000u },   /* the shared memory blocks above the stack */
        { 0x1F000000u, 0x00F00000u },   /* VRAM, its shadow copies, and what frame_interp.h puts after them (the picture made, the
                                           vertex copies, the touch screen's two), up to the DSP's */
        { 0x1FF00000u, 0x00100000u },   /* DSP RAM, the kernel's configuration and shared pages, the threads' storage */
    };
    for (size_t i = 0; i < sizeof fixed / sizeof fixed[0]; i++)
        if (nl_nx_guest_commit(fixed[i].at, fixed[i].size)) return NULL;
    /* With a game's whole memory (R held over a game: ~3.2 GB) all of the 3DS's first 512 MiB, as on a PC: the game reads
       places it was never given now and then (0x02F370FF as the opening begins), zeros on a PC and a crash here. Started
       from the album there is no room for it. */
    u64 total, used; nl_nx_memory(&total, &used);
    if (total >= (2048ull << 20)) {
        if (nl_nx_guest_commit(0, 0x20000000u)) return NULL;
    } else fprintf(stderr, "native: started from the album (%llu MiB for this program): too little memory for the game; hold R while starting a game instead\n",
                   (unsigned long long)(total >> 20));
    return base;
}
#endif   /* (the Switch 1's) */

/* ---- files ---- */

#define ASIDE_BYTES (256u << 10)
static uint8_t *g_aside;
static pthread_mutex_t g_aside_lock = PTHREAD_MUTEX_INITIALIZER;
static uint8_t *aside(void) { return g_aside ? g_aside : (g_aside = aligned_alloc(0x1000, ASIDE_BYTES)); }

void nl_nx_unbuffered(FILE *f) { if (f) setvbuf(f, NULL, _IONBF, 0); }

size_t nl_nx_fread(void *dst, size_t n, FILE *f) {
    size_t done = 0;
    pthread_mutex_lock(&g_aside_lock);
    uint8_t *b = aside();
    if (!b) { pthread_mutex_unlock(&g_aside_lock); return fread(dst, 1, n, f); }
    while (done < n) {
        const size_t want = n - done < ASIDE_BYTES ? n - done : ASIDE_BYTES, got = fread(b, 1, want, f);
        memcpy((uint8_t *)dst + done, b, got);
        done += got;
        if (got < want) break;
    }
    pthread_mutex_unlock(&g_aside_lock);
    return done;
}

size_t nl_nx_fwrite(const void *src, size_t n, FILE *f) {
    size_t done = 0;
    pthread_mutex_lock(&g_aside_lock);
    uint8_t *b = aside();
    if (!b) { pthread_mutex_unlock(&g_aside_lock); return fwrite(src, 1, n, f); }
    while (done < n) {
        const size_t want = n - done < ASIDE_BYTES ? n - done : ASIDE_BYTES;
        memcpy(b, (const uint8_t *)src + done, want);
        const size_t put = fwrite(b, 1, want, f);
        done += put;
        if (put < want) break;
    }
    pthread_mutex_unlock(&g_aside_lock);
    return done;
}

#ifdef __SWITCH2__
void nl_nx_memory_line(const char *when) {
    u64 total, used; nl_nx_memory(&total, &used);
    const u64 all = heapGetTotalSize(), left = heapGetFreeSize();
    fprintf(stderr, "[memory] %s: heap %llu MiB, %llu MiB of it free; the program %llu of %llu MiB\n", when, (unsigned long long)(all >> 20),
            (unsigned long long)(left >> 20), (unsigned long long)(used >> 20), (unsigned long long)(total >> 20));
}
#else
extern char *fake_heap_start, *fake_heap_end;   /* (libnx's heap, from its start: newlib's sbrk takes from it) */
void nl_nx_memory_line(const char *when) {
    const struct mallinfo m = mallinfo();
    u64 total, used; nl_nx_memory(&total, &used);
    fprintf(stderr, "[memory] %s: heap %u MiB, %u MiB of it taken by malloc (%u MiB in use, %u MiB free there), %u MiB never touched; "
            "the program %llu of %llu MiB\n", when, (unsigned)((size_t)(fake_heap_end - fake_heap_start) >> 20), (unsigned)(m.arena >> 20),
            (unsigned)(m.uordblks >> 20), (unsigned)(m.fordblks >> 20), (unsigned)(((size_t)(fake_heap_end - fake_heap_start) - m.arena) >> 20),
            (unsigned long long)(used >> 20), (unsigned long long)(total >> 20));
}
#endif

void nl_nx_memory(uint64_t *total, uint64_t *used) {
    u64 t = 0, u = 0;
    svcGetInfo(&t, InfoType_TotalMemorySize, CUR_PROCESS_HANDLE, 0);
    svcGetInfo(&u, InfoType_UsedMemorySize, CUR_PROCESS_HANDLE, 0);
    *total = t; *used = u;
}

uint64_t nl_nx_thread_cpu_ns(void) {
    u64 ticks = 0;
    const Result r = hosversionAtLeast(13, 0, 0) ? svcGetInfo(&ticks, InfoType_ThreadTickCount, CUR_THREAD_HANDLE, (u64)-1)
                                                 : svcGetInfo(&ticks, InfoType_ThreadTickCountDeprecated, CUR_THREAD_HANDLE, (u64)-1);
    return R_SUCCEEDED(r) ? armTicksToNs(ticks) : 0;
}

/* This thread before the others: the GX worker and its vertex worker (gsp.c, pica_sw.c), which a picture waits for and which
   wait for work most of the time. A program's lowest priority is 59, the one all threads have here (the kernel then gives
   each 10 ms in turn), so the shaders' compiles (k_background_thread does nothing here) took turns with them. */
void nl_nx_ahead(void) { if (!getenv("PWR_NX_SAME_PRIO")) svcSetThreadPriority(CUR_THREAD_HANDLE, NX_THREAD_PRIO - 1); }

static void *nx_thread_main(void *p) {
    NxStart s = *(NxStart *)p;
    free(p);
    if (s.prio >= 0) svcSetThreadPriority(CUR_THREAD_HANDLE, (u32)s.prio);
    if (g_core_mask) svcSetThreadCoreMask(CUR_THREAD_HANDLE, s.core, (u32)g_core_mask);
    return s.fn(s.arg);
}
int __real_pthread_create(pthread_t *t, const pthread_attr_t *a, void *(*fn)(void *), void *arg);
int __wrap_pthread_create(pthread_t *t, const pthread_attr_t *a, void *(*fn)(void *), void *arg) {
    core_mask_init();
    NxStart *s = malloc(sizeof *s);
    if (!s) return ENOMEM;
    s->fn = fn; s->arg = arg; s->prio = NX_THREAD_PRIO; s->core = -1;
    /* at least 1 MiB of stack (libnx's default is far smaller than the 8 MiB the runtime's threads have on Linux: a
       thread ran off its stack in malloc as 3DNewLand's title showed) */
    pthread_attr_t own;
    size_t stack = 0;
    if (a) { own = *a; pthread_attr_getstacksize(&own, &stack); }
    else pthread_attr_init(&own);
    if (stack < NX_MIN_STACK) pthread_attr_setstacksize(&own, NX_MIN_STACK);
    a = &own;
    if (g_core_mask) {   /* the next core of the mask, in turn */
        unsigned c = __atomic_fetch_add(&g_next_core, 1, __ATOMIC_RELAXED);
#ifdef __SWITCH2__
        u64 left = g_core_mask; for (c %= (unsigned)nl_nx_cores(); c; c--) left &= left - 1;   /* (as many threads for each) */
        s->core = (s32)__builtin_ctzll(left);
#else
        for (int tries = 0; tries < 4; tries++, c++) if (g_core_mask & (1u << (c % 4))) { s->core = (s32)(c % 4); break; }
#endif
    }
    const int r = __real_pthread_create(t, a, nx_thread_main, s);
    if (r) free(s);
    return r;
}

/* ---- the log's pipe ---- */

#define LOG_RING (1u << 20)
static char *g_ring;
static size_t g_ring_r, g_ring_w;   /* read and write counts (positions mod LOG_RING) */
#ifdef __SWITCH2__
static size_t g_ring_done;           /* what the writer has finished with: it is in the file */
#endif
static pthread_mutex_t g_ring_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_ring_cond = PTHREAD_COND_INITIALIZER;
static volatile int g_direct_fd = -1;
static const devoptab_t *g_prev_err, *g_prev_out;   /* nxlink's sockets, when it started us */

static ssize_t ring_write(struct _reent *r, void *fd, const char *ptr, size_t len) {
    (void)r; (void)fd;
    if (g_prev_err && g_prev_err->write_r) g_prev_err->write_r(r, fd, ptr, len);   /* the developer's console too */
    const int direct = g_direct_fd;
    if (direct >= 0) { size_t left = len; while (left) { const ssize_t w = write(direct, ptr + (len - left), left); if (w <= 0) break; left -= (size_t)w; } return (ssize_t)len; }
    pthread_mutex_lock(&g_ring_lock);
    for (size_t done = 0; done < len;) {
        size_t room = LOG_RING - (g_ring_w - g_ring_r);
        if (!room) {   /* the writer is behind: wait for it a little, else drop the rest */
            struct timespec until; clock_gettime(CLOCK_REALTIME, &until);
            until.tv_nsec += 100 * 1000000; if (until.tv_nsec >= 1000000000) { until.tv_sec++; until.tv_nsec -= 1000000000; }
            if (pthread_cond_timedwait(&g_ring_cond, &g_ring_lock, &until) && LOG_RING == g_ring_w - g_ring_r) break;
            continue;
        }
        size_t n = len - done; if (n > room) n = room;
        const size_t at = g_ring_w % LOG_RING; if (n > LOG_RING - at) n = LOG_RING - at;
        memcpy(g_ring + at, ptr + done, n);
        g_ring_w += n; done += n;
        pthread_cond_broadcast(&g_ring_cond);
    }
#ifdef __SWITCH2__
    if (nl_nx2_starting()) {   /* (until the game runs: the line is on the SD card before what it announces is done, as a crash leaves nothing else) */
        const size_t mine = g_ring_w; struct timespec until; clock_gettime(CLOCK_REALTIME, &until);
        until.tv_nsec += 250 * 1000000; if (until.tv_nsec >= 1000000000) { until.tv_sec++; until.tv_nsec -= 1000000000; }
        while ((ptrdiff_t)(g_ring_done - mine) < 0) if (pthread_cond_timedwait(&g_ring_cond, &g_ring_lock, &until)) break;
    }
#endif
    pthread_mutex_unlock(&g_ring_lock);
    return (ssize_t)len;
}

static devoptab_t g_ring_dev = { .name = "log", .write_r = ring_write };

void nl_nx_log_capture(int stdout_too) {
    if (!g_ring) g_ring = malloc(LOG_RING);
    if (!g_ring) return;
    g_prev_err = g_nxlink >= 0 ? devoptab_list[STD_ERR] : NULL;
    g_prev_out = devoptab_list[STD_OUT];
    devoptab_list[STD_ERR] = &g_ring_dev;
    if (stdout_too) devoptab_list[STD_OUT] = &g_ring_dev;
}

size_t nl_nx_log_read(char *buf, size_t n) {
    pthread_mutex_lock(&g_ring_lock);
#ifdef __SWITCH2__
    g_ring_done = g_ring_r; pthread_cond_broadcast(&g_ring_cond);   /* (asked for more: the last is written) */
#endif
    while (g_ring_w == g_ring_r) pthread_cond_wait(&g_ring_cond, &g_ring_lock);
    size_t have = g_ring_w - g_ring_r; if (have > n) have = n;
    const size_t at = g_ring_r % LOG_RING; if (have > LOG_RING - at) have = LOG_RING - at;
    memcpy(buf, g_ring + at, have);
    g_ring_r += have;
    pthread_cond_broadcast(&g_ring_cond);
    pthread_mutex_unlock(&g_ring_lock);
    return have;
}

void nl_nx_log_direct(int fd) { g_direct_fd = fd; }

/* ---- the native code's loader (dlfcn.h) ---- */

typedef struct NxLib {
    uint8_t *base;          /* where it runs */
    void *source;           /* the heap memory mapped there */
    size_t size;
    const Elf64_Sym *syms; size_t nsyms;
    const char *strs;
    char name[256];
} NxLib;

static NxLib *g_libs[4];
static char g_dlerror[512];
#define NX_GL_HANDLE ((void *)(uintptr_t)0x6C)
#define NX_EGL_HANDLE ((void *)(uintptr_t)0x6E)

static void dl_fail(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    vsnprintf(g_dlerror, sizeof g_dlerror, fmt, ap);
    va_end(ap);
}

static long g_stack_guard = 0x5e3a1d2c7b9f4e60L;
static void nx_cxa_finalize(void *d) { (void)d; }
static void nx_stack_chk_fail(void) { fprintf(stderr, "native: the native code's stack was overrun\n"); abort(); }
extern int __cxa_atexit(void (*fn)(void *), void *arg, void *dso);
/* What the native code may call (build_module.py's ANDROID_LIBC) */
static void *import(const char *name) {
    static const struct { const char *name; void *fn; } table[] = {
        {"memcpy", (void *)memcpy}, {"memmove", (void *)memmove}, {"memset", (void *)memset}, {"memcmp", (void *)memcmp},
        {"strlen", (void *)strlen}, {"strncmp", (void *)strncmp}, {"strcmp", (void *)strcmp}, {"malloc", (void *)malloc},
        {"calloc", (void *)calloc}, {"realloc", (void *)realloc}, {"free", (void *)free}, {"abort", (void *)abort},
        {"__cxa_atexit", (void *)__cxa_atexit}, {"__cxa_finalize", (void *)nx_cxa_finalize},
        {"__stack_chk_fail", (void *)nx_stack_chk_fail}, {"__stack_chk_guard", (void *)&g_stack_guard},
    };
    for (size_t i = 0; i < sizeof table / sizeof table[0]; i++) if (!strcmp(table[i].name, name)) return table[i].fn;
    return NULL;
}

#ifdef NL_OPENGL
static int is_gl_name(const char *path) {
    const char *base = strrchr(path, '/'); base = base ? base + 1 : path;
    return !strncmp(base, "libGL.", 6) || !strncmp(base, "libGL-", 6) || !strncmp(base, "libOpenGL", 9) || !strncmp(base, "libGLES", 7);
}
#endif

static NxLib *load_elf(const char *path) {
    /* its headers, then each segment read straight into place (the whole file is never held as well: the homebrew
       menu started from the album has ~245 MiB) */
    FILE *f = fopen(path, "rb");
    if (!f) { dl_fail("%s: %s", path, strerror(errno)); return NULL; }
    fseek(f, 0, SEEK_END); const long flen = ftell(f); fseek(f, 0, SEEK_SET);
    Elf64_Ehdr ehdr; static Elf64_Phdr phdr[32];
    if (flen < (long)sizeof ehdr || fread(&ehdr, sizeof ehdr, 1, f) != 1) { fclose(f); dl_fail("%s: could not be read", path); return NULL; }
    const Elf64_Ehdr *eh = &ehdr;
    if (memcmp(eh->e_ident, ELFMAG, SELFMAG) || eh->e_ident[EI_CLASS] != ELFCLASS64 || eh->e_machine != EM_AARCH64 ||
        eh->e_type != ET_DYN || eh->e_phnum > 32 || eh->e_phoff + (uint64_t)eh->e_phnum * sizeof(Elf64_Phdr) > (uint64_t)flen ||
        fseek(f, (long)eh->e_phoff, SEEK_SET) || fread(phdr, sizeof(Elf64_Phdr), eh->e_phnum, f) != eh->e_phnum) {
        fclose(f); dl_fail("%s: not an AArch64 shared library", path); return NULL;
    }
    const Elf64_Phdr *ph = phdr;
    uint64_t span = 0; const Elf64_Phdr *dyn = NULL;
    for (int i = 0; i < eh->e_phnum; i++) {
        if (ph[i].p_type == PT_LOAD && ph[i].p_vaddr + ph[i].p_memsz > span) span = ph[i].p_vaddr + ph[i].p_memsz;
        if (ph[i].p_type == PT_DYNAMIC) dyn = &ph[i];
    }
    span = (span + 0xfff) & ~0xfffull;
    uint8_t *src = span ? plain_heap(span) : NULL;
    if (!src || !dyn) { fclose(f); free(src); dl_fail("%s: no room (%llu MiB) or no dynamic section", path, (unsigned long long)(span >> 20)); return NULL; }
    memset(src, 0, span);
    for (int i = 0; i < eh->e_phnum; i++)
        if (ph[i].p_type == PT_LOAD && ph[i].p_filesz) {
            if (ph[i].p_offset + ph[i].p_filesz > (uint64_t)flen || fseek(f, (long)ph[i].p_offset, SEEK_SET) ||
                fread(src + ph[i].p_vaddr, 1, ph[i].p_filesz, f) != ph[i].p_filesz) { fclose(f); free(src); dl_fail("%s: cut short", path); return NULL; }
        }
    fclose(f);

    /* where it will run: free code space of its size */
    virtmemLock();
    uint8_t *base = virtmemFindCodeMemory(span, 0x1000);
    VirtmemReservation *rv = base ? virtmemAddReservation(base, span) : NULL;
    virtmemUnlock();
    if (!rv) { free(src); dl_fail("%s: no address space for %llu MiB of code", path, (unsigned long long)(span >> 20)); return NULL; }

    /* the dynamic section: its relocations and symbols, relocated for `base` while still in `src` */
    const Elf64_Rela *rela = NULL, *jmprel = NULL; size_t relasz = 0, jmpsz = 0;
    const Elf64_Sym *syms = NULL; const char *strs = NULL; const uint32_t *hash = NULL, *gnu_hash = NULL;
    for (const Elf64_Dyn *d = (const Elf64_Dyn *)(src + dyn->p_vaddr); d->d_tag != DT_NULL; d++) {
        switch (d->d_tag) {
        case DT_RELA: rela = (const Elf64_Rela *)(src + d->d_un.d_ptr); break;
        case DT_RELASZ: relasz = d->d_un.d_val; break;
        case DT_JMPREL: jmprel = (const Elf64_Rela *)(src + d->d_un.d_ptr); break;
        case DT_PLTRELSZ: jmpsz = d->d_un.d_val; break;
        case DT_SYMTAB: syms = (const Elf64_Sym *)(src + d->d_un.d_ptr); break;
        case DT_STRTAB: strs = (const char *)(src + d->d_un.d_ptr); break;
        case DT_HASH: hash = (const uint32_t *)(src + d->d_un.d_ptr); break;
        case DT_GNU_HASH: gnu_hash = (const uint32_t *)(src + d->d_un.d_ptr); break;
        default: break;
        }
    }
    size_t nsyms = hash ? hash[1] : 0;
    if (!nsyms && gnu_hash) {   /* the highest symbol a bucket or chain names, + 1 */
        const uint32_t nbuckets = gnu_hash[0], symoffset = gnu_hash[1], bloom = gnu_hash[2];
        const uint32_t *buckets = gnu_hash + 4 + bloom * 2, *chain = buckets + nbuckets;
        uint32_t last = 0;
        for (uint32_t b = 0; b < nbuckets; b++) if (buckets[b] > last) last = buckets[b];
        if (last >= symoffset) { while (!(chain[last - symoffset] & 1)) last++; nsyms = last + 1; }
        else nsyms = symoffset;
    }
    for (int pass = 0; pass < 2; pass++) {
        const Elf64_Rela *r = pass ? jmprel : rela; const size_t n = (pass ? jmpsz : relasz) / sizeof(Elf64_Rela);
        for (size_t i = 0; r && i < n; i++) {
            uint64_t *at = (uint64_t *)(src + r[i].r_offset);
            const uint32_t type = ELF64_R_TYPE(r[i].r_info), si = ELF64_R_SYM(r[i].r_info);
            if (type == R_AARCH64_RELATIVE) { *at = (uint64_t)(uintptr_t)base + (uint64_t)r[i].r_addend; continue; }
            if (type != R_AARCH64_ABS64 && type != R_AARCH64_GLOB_DAT && type != R_AARCH64_JUMP_SLOT) {
                free(src); dl_fail("%s: relocation type %u is not handled", path, type); return NULL;
            }
            uint64_t value = 0;
            if (syms && si) {
                const Elf64_Sym *s = &syms[si];
                if (s->st_shndx != SHN_UNDEF) value = (uint64_t)(uintptr_t)base + s->st_value;
                else {
                    void *fn = import(strs + s->st_name);
                    if (!fn && ELF64_ST_BIND(s->st_info) != STB_WEAK) { free(src); dl_fail("%s: needs %s", path, strs + s->st_name); return NULL; }
                    value = (uint64_t)(uintptr_t)fn;
                }
            }
            *at = value + (type == R_AARCH64_JUMP_SLOT ? 0 : (uint64_t)r[i].r_addend);
        }
    }
    armDCacheFlush(src, span);

#ifdef __SWITCH2__
    /* kaiHEN maps it: a page's permission is given along, and what is not named is read only */
    KaihenJitImageRange range[32]; size_t ranges = 0; uint64_t before = 0;
    for (int i = 0; i < eh->e_phnum; i++) {
        if (ph[i].p_type != PT_LOAD || !ph[i].p_memsz) continue;
        const uint64_t lo = ph[i].p_vaddr & ~0xfffull, hi = (ph[i].p_vaddr + ph[i].p_memsz + 0xfff) & ~0xfffull;
        if (lo < before) { free(src); dl_fail("%s: two of its segments share a page (0x%llx)", path, (unsigned long long)lo); return NULL; }
        before = hi;
        range[ranges++] = (KaihenJitImageRange){ .offset = lo, .size = hi - lo,
                                                 .permission = (ph[i].p_flags & PF_X) ? Perm_Rx : (ph[i].p_flags & PF_W) ? Perm_Rw : Perm_R };
    }
    const Result res = kaihenMapJitImage(base, src, span, range, ranges);
    if (R_FAILED(res)) { free(src); dl_fail("%s: kaiHEN could not map the code (0x%x)", path, res); return NULL; }
    for (size_t i = 0; i < ranges; i++) if (range[i].permission == Perm_Rx) armICacheInvalidate(base + range[i].offset, range[i].size);
#else
    const Handle proc = own_process();
    Result res = svcMapProcessCodeMemory(proc, (u64)(uintptr_t)base, (u64)(uintptr_t)src, span);
    if (R_FAILED(res)) { free(src); dl_fail("%s: the code could not be mapped (0x%x)", path, res); return NULL; }
    for (int i = 0; i < eh->e_phnum; i++) {
        if (ph[i].p_type != PT_LOAD) continue;
        const uint64_t lo = ph[i].p_vaddr & ~0xfffull, hi = (ph[i].p_vaddr + ph[i].p_memsz + 0xfff) & ~0xfffull;
        const u32 perm = (ph[i].p_flags & PF_X) ? Perm_Rx : (ph[i].p_flags & PF_W) ? Perm_Rw : Perm_R;
        res = svcSetProcessMemoryPermission(proc, (u64)(uintptr_t)base + lo, hi - lo, perm);
        if (R_FAILED(res)) { dl_fail("%s: its segment at 0x%llx could not be made %s (0x%x)", path, (unsigned long long)lo,
                                     perm == Perm_Rx ? "executable" : perm == Perm_Rw ? "writable" : "read-only", res); return NULL; }
        if (perm == Perm_Rx) armICacheInvalidate(base + lo, hi - lo);
    }
#endif
    NxLib *lib = calloc(1, sizeof *lib);
    lib->base = base; lib->source = src; lib->size = span;
    lib->syms = (const Elf64_Sym *)(syms ? (const uint8_t *)syms - src + base : NULL); lib->nsyms = nsyms;
    lib->strs = strs ? (const char *)((const uint8_t *)strs - src + base) : NULL;
    const char *slash = strrchr(path, '/');
    snprintf(lib->name, sizeof lib->name, "%s", slash ? slash + 1 : path);
    fprintf(stderr, "native: %s loaded at %p (%llu MiB)\n", lib->name, (void *)base, (unsigned long long)(span >> 20));
    return lib;
}

void *dlopen(const char *path, int flags) {
    g_dlerror[0] = 0;
#ifdef NL_OPENGL
    if (!path) return NX_GL_HANDLE;
#else
    if (!path) { dl_fail("the program itself cannot be looked through"); return NULL; }
#endif
    const char *base = strrchr(path, '/'); base = base ? base + 1 : path;
#ifdef NL_OPENGL
    if (!strncmp(base, "libEGL", 6)) return NX_EGL_HANDLE;
    if (is_gl_name(path)) return NX_GL_HANDLE;
#endif
    if (flags & RTLD_NOLOAD) { dl_fail("%s: not loaded", path); return NULL; }
    if (!strncmp(base, "libvulkan", 9) || !strncmp(base, "libGLX", 6)) { dl_fail("%s: not on the Switch", path); return NULL; }
    for (size_t i = 0; i < sizeof g_libs / sizeof g_libs[0]; i++) {
        if (g_libs[i]) continue;
        g_libs[i] = load_elf(path);
        return g_libs[i];
    }
    dl_fail("%s: too many libraries", path);
    return NULL;
}

void *dlsym(void *handle, const char *name) {
#ifdef NL_OPENGL
    if (handle == NX_GL_HANDLE || handle == NX_EGL_HANDLE) {
        if (!strcmp(name, "eglGetProcAddress")) return (void *)eglGetProcAddress;
        if (!strncmp(name, "glX", 3)) return NULL;
        return (void *)eglGetProcAddress(name);
    }
#endif
    const NxLib *lib = handle;
    for (size_t i = 0; lib && lib->syms && i < lib->nsyms; i++) {
        const Elf64_Sym *s = &lib->syms[i];
        if (s->st_shndx != SHN_UNDEF && s->st_name && !strcmp(lib->strs + s->st_name, name)) return lib->base + s->st_value;
    }
    dl_fail("%s: not found", name);
    return NULL;
}

int dlclose(void *handle) { (void)handle; return 0; }   /* the native code stays for the program's life */
char *dlerror(void) { return g_dlerror[0] ? g_dlerror : NULL; }

/* ---- code made at run time (pica_vsjit.h: the game's vertex shaders) ----
   libnx's JIT buffer: under hbloader the process's own handle lets it map the buffer as code and switch it between
   writable and executable (each program is written while nothing runs from it: the GX thread makes them between
   draws, before its helpers start); with the kernel's code memory, written through one mapping and run through another. */
static Jit g_jit; static int g_jit_on; static size_t g_jit_used;
void *nl_nx_jit_put(const void *code, size_t bytes, int reset) {
    if (!g_jit_on) {
        const Result r = getenv("PWR_VS_NO_JIT") ? 1 : jitCreate(&g_jit, 2u << 20);
        g_jit_on = R_SUCCEEDED(r) ? 1 : -1;
        if (g_jit_on > 0) fprintf(stderr, "nx: code made at run time: a %u KB buffer (%s)\n", (unsigned)(g_jit.size >> 10), g_jit.type == JitType_CodeMemory ? "code memory" : "process memory permission");
        else fprintf(stderr, "nx: code made at run time: none to be had (0x%x)\n", (unsigned)r);
    }
    if (g_jit_on < 0) return NULL;
    if (reset) g_jit_used = 0;
    if (!code) return NULL;
    const size_t room = (bytes + 63) & ~(size_t)63;
    if (g_jit_used + room > g_jit.size) return NULL;
    if (R_FAILED(jitTransitionToWritable(&g_jit))) return NULL;
    memcpy((uint8_t *)jitGetRwAddr(&g_jit) + g_jit_used, code, bytes);
    if (R_FAILED(jitTransitionToExecutable(&g_jit))) { g_jit_on = -1; fprintf(stderr, "nx: code made at run time: could not be made executable\n"); return NULL; }
    /* (PWR_VS_JIT_RW=1, a test in Eden: its processor at times found the second mapping empty on a program's first run
       and skipped every instruction, 2026-12-20; the first mapping runs there) */
    static int rw = -1; if (rw < 0) rw = getenv("PWR_VS_JIT_RW") != NULL;
    void *at = (uint8_t *)(rw ? jitGetRwAddr(&g_jit) : jitGetRxAddr(&g_jit)) + g_jit_used;
    g_jit_used += room;
    return at;
}

/* ---- what the end needs (nx_end.c) ---- */

#ifdef NL_OPENGL
/* OpenGL's lock let go of by a thread that ends with it */
void nx_gl_leave(void) { while (mutexIsLockedByCurrentThread(&g_gl_lock.lock) && g_gl_lock.counter) rmutexUnlock(&g_gl_lock); }
void nx_gl_finish(void) { void (*finish)(void) = (void (*)(void))eglGetProcAddress("glFinish"); if (finish && eglGetCurrentContext() != EGL_NO_CONTEXT) finish(); }
#else
void nx_gl_leave(void) {}
void nx_gl_finish(void) { extern void video_gpu_idle(void); video_gpu_idle(); }
#endif
void nx_image(uint64_t *lo, uint64_t *hi) { image_range(); *lo = g_image_lo; *hi = g_image_hi; }
void nx_log_line(const char *line, size_t n) { if (g_direct_fd >= 0) { if (write(g_direct_fd, line, n) < 0) return; fsync(g_direct_fd); } }
void nx_files_close(void) {
    if (g_direct_fd >= 0) fsync(g_direct_fd);
    g_direct_fd = -1;
    for (int fd = 3; fd < 1024; fd++) close(fd);
    romfsExit();
    if (g_nxlink >= 0) socketExit();
}
/* what is still open of the system's services but libnx's own (__appExit closes those): SDL's battery, the clocks */
void nx_services_close(void) { for (int i = 0; i < 8; i++) { psmExit(); clkrstExit(); pcvExit(); } }   /* (counted; more do nothing) */
#ifdef __SWITCH2__
int nx_unmap_all(void) {
    if (g_jit_on > 0 && R_FAILED(jitClose(&g_jit))) return -1;
    g_jit_on = -1;
    for (size_t i = 0; i < sizeof g_libs / sizeof g_libs[0]; i++) if (g_libs[i]) {
        const Result r = kaihenUnmapJitImage(g_libs[i]->base, g_libs[i]->source, g_libs[i]->size);
        if (R_FAILED(r)) {
            char line[160]; const int w = snprintf(line, sizeof line, "[end] the game's code at %p could not be given back: 0x%x\n", (void *)g_libs[i]->base, r);
            nx_log_line(line, (size_t)w);
            return -1;
        }
        g_libs[i] = NULL;
    }
    return 0;
}
#else
/* A mapping of heap memory as a program's own undone, a piece at a time: the system takes only one kind of memory at once */
static int unmap(uint8_t *at, void *src, size_t bytes, const char *what) {
    for (size_t o = 0; o < bytes;) {
        MemoryInfo mi = { 0 }; u32 page;
        Result r = svcQueryMemory(&mi, &page, (u64)(uintptr_t)(at + o));
        const u64 end = mi.addr + mi.size, left = bytes - o;
        const size_t n = R_SUCCEEDED(r) && end > (u64)(uintptr_t)(at + o) && end - (u64)(uintptr_t)(at + o) < left ? (size_t)(end - (u64)(uintptr_t)(at + o)) : left;
        if (R_SUCCEEDED(r)) r = svcUnmapProcessCodeMemory(own_process(), (u64)(uintptr_t)(at + o), (u64)(uintptr_t)src + o, n);
        if (R_FAILED(r)) {
            char line[200]; const int w = snprintf(line, sizeof line, "[end] %s at %p (%zu KiB) could not be given back: 0x%x\n", what, (void *)(at + o), n >> 10, r);
            nx_log_line(line, (size_t)w);
            return -1;
        }
        o += n;
    }
    return 0;
}
int nx_unmap_all(void) {
    if (g_maps_lost) return -1;
    if (g_jit_on > 0 && R_FAILED(jitClose(&g_jit))) return -1;
    g_jit_on = -1;
    for (size_t i = 0; i < sizeof g_libs / sizeof g_libs[0]; i++) if (g_libs[i]) { if (unmap(g_libs[i]->base, g_libs[i]->source, g_libs[i]->size, "the game's code")) return -1; g_libs[i] = NULL; }
    while (g_nmaps) { g_nmaps--; if (unmap(g_maps[g_nmaps].at, g_maps[g_nmaps].src, g_maps[g_nmaps].bytes, "the 3DS's memory")) return -1; }
    return 0;
}
#endif

/* ---- the crash report ---- */

int nl_nx_where(uintptr_t addr, char *out, size_t n) {
    image_range();
    if (addr >= g_image_lo && addr < g_image_hi) { snprintf(out, n, NX_NRO_NAME "+0x%lx", (unsigned long)(addr - g_image_lo)); return 1; }
    for (size_t i = 0; i < sizeof g_libs / sizeof g_libs[0]; i++) {
        const NxLib *l = g_libs[i];
        if (l && addr >= (uintptr_t)l->base && addr < (uintptr_t)l->base + l->size) {
            snprintf(out, n, "%s+0x%lx", l->name, (unsigned long)(addr - (uintptr_t)l->base));
            return 1;
        }
    }
    snprintf(out, n, "0x%lx", (unsigned long)addr);
    return 0;
}

/* ---- where a thread's time goes (PWR_NX_SAMPLE=gx|main|game, a test) ----
   The thread paused every millisecond by one of a higher priority, and where it was counted (8-byte pieces) with the calls
   that led there when it waits in a system call; every 10 s the counts go to the log (sample: <count> <where> [< <caller>]...),
   for tools that know the functions' names (aarch64-none-elf-nm). */
#define SAMPLE_SLOTS 16384
#define SAMPLE_CALLS 5
static struct { uintptr_t at[1 + SAMPLE_CALLS]; uint32_t n; } g_samples[SAMPLE_SLOTS];
static Thread *g_sampled; static char g_sample_name[16];
static void sampler(void *arg) {
    (void)arg;
    uint64_t total = 0, told = armGetSystemTick();
    for (;;) {
        svcSleepThread(1000000LL);
        Thread *t = __atomic_load_n(&g_sampled, __ATOMIC_ACQUIRE);
        if (!t) continue;
        ThreadContext c; memset(&c, 0, sizeof c);
        if (R_FAILED(threadPause(t))) continue;
        uintptr_t at[1 + SAMPLE_CALLS] = { 0 };
        const Result r = threadDumpContext(&c, t);
        if (R_SUCCEEDED(r)) {
            at[0] = (uintptr_t)c.pc.x & ~(uintptr_t)7;
            static int all_calls = -1; if (all_calls < 0) all_calls = getenv("PWR_NX_SAMPLE_CALLS") != NULL;   /* (the calls for every sample) */
            if (all_calls || (at[0] >= (uintptr_t)&svcSetHeapSize && at[0] < (uintptr_t)&svcCallSecureMonitor + 64)) {   /* (libnx's system calls lie together) */
                at[1] = (uintptr_t)c.lr;
                uintptr_t fp = (uintptr_t)c.fp; const uintptr_t lo = (uintptr_t)t->stack_mirror, hi = lo + t->stack_sz;
                for (int i = 2; i <= SAMPLE_CALLS && fp >= lo && fp + 16 <= hi && !(fp & 7); i++) { at[i] = ((const uintptr_t *)fp)[1]; const uintptr_t next = ((const uintptr_t *)fp)[0]; if (next <= fp) break; fp = next; }
            }
        }
        threadResume(t);
        if (R_FAILED(r)) continue;
        uint64_t k = 0; for (int i = 0; i <= SAMPLE_CALLS; i++) k = (k ^ at[i]) * 0x9E3779B97F4A7C15ull, k ^= k >> 29;
        uint32_t h = (uint32_t)(k % SAMPLE_SLOTS);
        for (int i = 0; i < 64; i++, h = (h + 1) % SAMPLE_SLOTS) if (!g_samples[h].n || !memcmp(g_samples[h].at, at, sizeof at)) { memcpy(g_samples[h].at, at, sizeof at); g_samples[h].n++; break; }
        total++;
        if (armTicksToNs(armGetSystemTick() - told) < 10000000000ull) continue;
        told = armGetSystemTick();
        fprintf(stderr, "sample: ---- %s thread, %llu samples\n", g_sample_name, (unsigned long long)total);
        for (int i = 0; i < SAMPLE_SLOTS; i++) if (g_samples[i].n * 4000ull >= total) {
            char line[600]; size_t w = 0;
            for (int q = 0; q <= SAMPLE_CALLS && g_samples[i].at[q]; q++) { char a[96]; nl_nx_where(g_samples[i].at[q], a, sizeof a); w += (size_t)snprintf(line + w, sizeof line - w, "%s%s", q ? " < " : "", a); }
            fprintf(stderr, "sample: %u %s\n", g_samples[i].n, line);
        }
        memset(g_samples, 0, sizeof g_samples); total = 0;
    }
}
void nl_nx_sample_me(const char *name) {   /* the calling thread, when it is the one asked for */
    static const char *want; static int looked; static Thread th;
    if (!looked) { looked = 1; want = getenv("PWR_NX_SAMPLE"); }
    if (!want || strcmp(want, name) || g_sampled) return;
    snprintf(g_sample_name, sizeof g_sample_name, "%s", name);
    __atomic_store_n(&g_sampled, threadGetSelf(), __ATOMIC_RELEASE);
    if (R_SUCCEEDED(threadCreate(&th, sampler, NULL, NULL, 0x8000, 0x1C, 2))) threadStart(&th);
}

alignas(16) u8 __nx_exception_stack[0x8000];
u64 __nx_exception_stack_size = sizeof(__nx_exception_stack);
static volatile int g_crash_on;

void nl_nx_crash_report(void) { g_crash_on = 1; }

void __libnx_exception_handler(ThreadExceptionDump *ctx) {
    static volatile int once;
    if (!g_crash_on || __atomic_exchange_n(&once, 1, __ATOMIC_SEQ_CST)) return;
    const char *what = "an exception";
    switch (ctx->error_desc) {
    case ThreadExceptionDesc_InstructionAbort: what = "an instruction abort (code that is not there)"; break;
    case ThreadExceptionDesc_MisalignedPC: what = "a misaligned program counter"; break;
    case ThreadExceptionDesc_MisalignedSP: what = "a misaligned stack pointer"; break;
    case ThreadExceptionDesc_SError: what = "an SError"; break;
    case ThreadExceptionDesc_BadSVC: what = "a system call it may not make"; break;
    case ThreadExceptionDesc_Trap: what = "a trap (an instruction this processor lacks, or a breakpoint)"; break;
    case ThreadExceptionDesc_Other: what = "a data abort (memory that is not there)"; break;
    default: break;
    }
    char pc[160], lr[160];
    nl_nx_where((uintptr_t)ctx->pc.x, pc, sizeof pc);
    nl_nx_where((uintptr_t)ctx->lr.x, lr, sizeof lr);
    fprintf(stderr, "native: CRASH: %s (0x%x, ESR 0x%x) at %s, address 0x%llx; lr %s, sp 0x%llx\n", what, ctx->error_desc, ctx->esr,
            pc, (unsigned long long)ctx->far.x, lr, (unsigned long long)ctx->sp.x);
    /* inside the 3DS's memory: the game's own address (a PC gives zeros where it was never given any, PWR_STRAY there
       names such a read; #50) */
    if (g_guest && ctx->far.x >= (u64)(uintptr_t)g_guest && ctx->far.x - (u64)(uintptr_t)g_guest < (1ull << 32)) {
        const u32 at = (u32)(ctx->far.x - (u64)(uintptr_t)g_guest);
        fprintf(stderr, "native:   the 3DS's address %08x (%s)\n", at, nl_nx_guest_present(at) ? "given" : "never given");
    }
    fprintf(stderr, "native:   called from (frame pointers):\n");
    uintptr_t fp = (uintptr_t)ctx->fp.x;
    for (int i = 0; i < 32 && fp && !(fp & 7); i++) {
        MemoryInfo mi; u32 pi;
        if (R_FAILED(svcQueryMemory(&mi, &pi, fp)) || !(mi.perm & Perm_R) || fp + 16 > mi.addr + mi.size) break;
        const uintptr_t next = ((const uintptr_t *)fp)[0], ret = ((const uintptr_t *)fp)[1];
        char at[160]; nl_nx_where(ret, at, sizeof at);
        fprintf(stderr, "native:     %s\n", at);
        if (next <= fp) break;
        fp = next;
    }
    fflush(stderr);
    log_crash_sync();
    nl_nx_clocks_restore();
}

/* ---- the system ---- */

#ifdef __SWITCH2__
void nl_nx_system_text(char *out, size_t n) {   /* (only what needs no service a game may lack) */
    const u32 v = hosversionGet(); char loader[96];
    nl_nx2_loader_text(loader, sizeof loader);
    image_range();
    snprintf(out, n, "Horizon %u.%u.%u, %s, Switch 2, %d cores; " NX_NRO_NAME " at %p", (unsigned)HOSVER_MAJOR(v), (unsigned)HOSVER_MINOR(v), (unsigned)HOSVER_MICRO(v),
             loader, nl_nx_cores(), (void *)g_image_lo);
}
#else
void nl_nx_system_text(char *out, size_t n) {
    char fw[64] = "?";
    if (R_SUCCEEDED(setsysInitialize())) {
        SetSysFirmwareVersion v;
        if (R_SUCCEEDED(setsysGetFirmwareVersion(&v))) snprintf(fw, sizeof fw, "%s", v.display_version);
        setsysExit();
    }
    char ams[96] = "";
    u64 cfg = 0;
    if (R_SUCCEEDED(splInitialize())) {
        if (R_SUCCEEDED(splGetConfig((SplConfigItem)65000, &cfg)))
            snprintf(ams, sizeof ams, ", Atmosphere %u.%u.%u", (unsigned)((cfg >> 56) & 0xff), (unsigned)((cfg >> 48) & 0xff), (unsigned)((cfg >> 40) & 0xff));
        u64 hw = 0;
        if (R_SUCCEEDED(splGetConfig(SplConfigItem_HardwareType, &hw))) {
            static const char *const names[] = {"Icosa (Switch)", "Copper", "Hoag (Switch Lite)", "Iowa (Switch, 2019)", "Calcio", "Aula (Switch OLED)"};
            const size_t at = strlen(ams);
            snprintf(ams + at, sizeof ams - at, ", %s", hw < sizeof names / sizeof names[0] ? names[hw] : "?");
        }
        splExit();
    }
    image_range();
    snprintf(out, n, "Horizon %s%s; " NX_NRO_NAME " at %p", fw, ams, (void *)g_image_lo);   /* (a crash's addresses, a debugger's) */
}
#endif

/* ---- the C library's gaps ---- */

time_t nl_nx_timegm(struct tm *tm) {   /* days from the civil date (Howard Hinnant's), then the seconds */
    long long y = tm->tm_year + 1900LL, m = tm->tm_mon + 1;
    y -= m <= 2;
    const long long era = (y >= 0 ? y : y - 399) / 400, yoe = y - era * 400;
    const long long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + tm->tm_mday - 1, doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    const long long days = era * 146097 + doe - 719468;
    return (time_t)(days * 86400 + tm->tm_hour * 3600LL + tm->tm_min * 60LL + tm->tm_sec);
}
