/* tools/pcprof.c   a sampling profiler for the PC build, loaded with LD_PRELOAD (perf needs rights a normal user lacks).
   Every thread gets a CPU-time timer (1 ms of its own processor time) whose signal notes the instruction and its callers;
   the counts go to $PCPROF_OUT at the end: "<thread> <count> <module+offset> [< <caller>]...". It also gives the port's
   second OpenGL context no surface when SDL's windowless driver cannot share the window's (pica_gl.c then runs on the GPU).
   gcc -O2 -shared -fPIC -o .deps/prof/pcprof.so tools/pcprof.c -ldl -lpthread */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <execinfo.h>
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/syscall.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>
#define DEPTH 5
#define SLOTS (1u << 18)
typedef struct { uintptr_t at[DEPTH]; uint32_t tid, n; } Slot;
static Slot *slots; static volatile int on; static double from_s = 0, to_s = 1e9; static struct timespec t0;
static __thread int busy;
static double since(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double)(t.tv_sec - t0.tv_sec) + (double)(t.tv_nsec - t0.tv_nsec) * 1e-9; }
static void hit(int sig, siginfo_t *si, void *uc) {
    (void)sig; (void)si;
    if (!on || busy) return;
    const double s = since(); if (s < from_s || s > to_s) return;
    busy = 1;
    void *bt[DEPTH + 3]; uintptr_t at[DEPTH] = { (uintptr_t)((ucontext_t *)uc)->uc_mcontext.gregs[REG_RIP] };
    int n = backtrace(bt, DEPTH + 3), k = 1, i = 0;
    while (i < n && (uintptr_t)bt[i] != at[0]) i++;   /* (the handler's own frames) */
    for (i++; i < n && k < DEPTH; i++) at[k++] = (uintptr_t)bt[i];
    const uint32_t tid = (uint32_t)syscall(SYS_gettid);
    uint64_t h = tid; for (int q = 0; q < DEPTH; q++) h = (h ^ at[q]) * 0x9E3779B97F4A7C15ull, h ^= h >> 29;
    for (uint32_t j = 0; j < 256; j++) {
        Slot *e = &slots[(h + j) & (SLOTS - 1)]; uint32_t z = 0;
        if (e->tid == tid && !memcmp(e->at, at, sizeof at)) { e->n++; break; }
        if (!e->tid && __atomic_compare_exchange_n(&e->tid, &z, tid, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) { memcpy(e->at, at, sizeof at); e->n = 1; break; }
    }
    busy = 0;
}
static void arm(void) {
    struct sigevent ev = { .sigev_notify = SIGEV_THREAD_ID, .sigev_signo = SIGPROF }; ev._sigev_un._tid = (int)syscall(SYS_gettid);
    timer_t t; struct itimerspec it = { { 0, 1000000 }, { 0, 1000000 } };
    if (!timer_create(CLOCK_THREAD_CPUTIME_ID, &ev, &t)) timer_settime(t, 0, &it, NULL);
}
typedef struct { void *(*fn)(void *); void *arg; } Start;
static void *started(void *p) { Start s = *(Start *)p; free(p); arm(); return s.fn(s.arg); }
int pthread_create(pthread_t *t, const pthread_attr_t *a, void *(*fn)(void *), void *arg) {
    static int (*real)(pthread_t *, const pthread_attr_t *, void *(*)(void *), void *); if (!real) *(void **)&real = dlsym(RTLD_NEXT, "pthread_create");
    if (!on) return real(t, a, fn, arg);
    Start *s = malloc(sizeof *s); s->fn = fn; s->arg = arg; return real(t, a, started, s);
}
static void line(FILE *f, uintptr_t a) {
    Dl_info d; if (a && dladdr((void *)a, &d) && d.dli_fname) { const char *b = strrchr(d.dli_fname, '/'); fprintf(f, "%s+0x%lx", b ? b + 1 : d.dli_fname, (unsigned long)(a - (uintptr_t)d.dli_fbase)); } else fprintf(f, "0x%lx", (unsigned long)a);
}
static void done(void) {
    if (!on) return; on = 0;
    FILE *f = fopen(getenv("PCPROF_OUT"), "w"); if (!f) return;
    for (uint32_t i = 0; i < SLOTS; i++) if (slots[i].n) {
        fprintf(f, "%u %u ", slots[i].tid, slots[i].n);
        for (int q = 0; q < DEPTH && slots[i].at[q]; q++) { if (q) fputs(" < ", f); line(f, slots[i].at[q]); }
        fputc('\n', f);
    }
    fclose(f);
}
static void *watch(void *p) { (void)p; struct timespec ts = { 0, 200000000 }; while (since() < to_s) nanosleep(&ts, NULL); done(); return NULL; }
__attribute__((constructor)) static void begin(void) {
    clock_gettime(CLOCK_MONOTONIC, &t0);
    if (!getenv("PCPROF_OUT") || strncmp(program_invocation_short_name, "3dnewland", 9)) return;   /* (not the timeout before it) */
    if (getenv("PCPROF_FROM")) from_s = atof(getenv("PCPROF_FROM"));
    if (getenv("PCPROF_TO")) to_s = atof(getenv("PCPROF_TO"));
    slots = calloc(SLOTS, sizeof *slots); void *b[4]; backtrace(b, 4);   /* (loads the unwinder now, not in a signal) */
    struct sigaction sa = { .sa_sigaction = hit, .sa_flags = SA_SIGINFO | SA_RESTART }; sigaction(SIGPROF, &sa, NULL);
    pthread_t w; int (*real)(pthread_t *, const pthread_attr_t *, void *(*)(void *), void *); *(void **)&real = dlsym(RTLD_NEXT, "pthread_create");
    real(&w, NULL, watch, NULL);
    on = 1; arm();
}
/* SDL's windowless driver: one surface, so a second thread's context goes without (its contexts are EGL's own) */
static void *egl(const char *n) { static void *l; if (!l) l = dlopen("libEGL.so.1", RTLD_LAZY | RTLD_GLOBAL); return l ? dlsym(l, n) : NULL; }
static void *egl_dpy; static __thread void *bare;
int SDL_GL_MakeCurrent(void *w, void *c) {
    static int (*real)(void *, void *); if (!real) *(void **)&real = dlsym(RTLD_NEXT, "SDL_GL_MakeCurrent");
    const int r = real(w, c); bare = NULL;
    if (!r) { if (c && !egl_dpy) { void *(*cur)(void); *(void **)&cur = egl("eglGetCurrentDisplay"); if (cur) egl_dpy = cur(); } return 0; }
    unsigned (*mc)(void *, void *, void *, void *); *(void **)&mc = egl("eglMakeCurrent");
    if (c && egl_dpy && mc && mc(egl_dpy, NULL, NULL, c)) { bare = c; return 0; }
    return r;
}
void *SDL_GL_GetCurrentContext(void) {
    static void *(*real)(void); if (!real) *(void **)&real = dlsym(RTLD_NEXT, "SDL_GL_GetCurrentContext");
    return bare ? bare : real();
}
