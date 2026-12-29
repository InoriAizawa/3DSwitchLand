/* Each thread's processor time per picture, in the log ("native: threads: ..."): what a slow console is short of. The
 * threads name themselves at their start (nl_thread_note); main.c asks for the line with its load line. The time is the
 * system's own count (Horizon's thread ticks, elsewhere the thread's CPU clock), so it holds waits out and, unlike the
 * GX commands' time, says how much of it was work. */
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef __SWITCH__
#include <switch.h>
#endif

#define NTHREADS 64
static struct { char name[16]; uint64_t last; int used;
#ifdef __SWITCH__
    Handle h;
#elif !defined(_WIN32)
    clockid_t clock;
#endif
} th[NTHREADS];
static pthread_mutex_t TL = PTHREAD_MUTEX_INITIALIZER;
static __thread int mine = -1;

static uint64_t cpu_ns(int i) {
#ifdef __SWITCH__
    u64 t = 0;
    const Result r = svcGetInfo(&t, hosversionAtLeast(13, 0, 0) ? InfoType_ThreadTickCount : InfoType_ThreadTickCountDeprecated, th[i].h, (u64)-1);
    return R_SUCCEEDED(r) ? armTicksToNs(t) : 0;
#elif !defined(_WIN32)
    struct timespec t; return clock_gettime(th[i].clock, &t) ? 0 : (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec;
#else
    (void)i; return 0;
#endif
}
void nl_thread_note(const char *name, int number) {
    pthread_mutex_lock(&TL);
    for (int i = 0; i < NTHREADS && mine < 0; i++) if (!th[i].used) {
        if (number >= 0) snprintf(th[i].name, sizeof th[i].name, "%s %d", name, number); else snprintf(th[i].name, sizeof th[i].name, "%s", name);
#ifdef __SWITCH__
        th[i].h = threadGetCurHandle();
        if (getenv("PWR_NX_THREADS")) { u64 id = 0; svcGetThreadId(&id, CUR_THREAD_HANDLE); fprintf(stderr, "threads: %llu is %s\n", (unsigned long long)id, th[i].name); }   /* (tools/emulator.sh: the emulator has no thread ticks) */
#elif !defined(_WIN32)
        if (pthread_getcpuclockid(pthread_self(), &th[i].clock)) break;
#endif
        th[i].used = 1; mine = i; th[i].last = cpu_ns(i);
    }
    pthread_mutex_unlock(&TL);
}
void nl_thread_gone(void) {   /* at its end: its handle may be another's next */
    pthread_mutex_lock(&TL);
    if (mine >= 0) { th[mine].used = 0; mine = -1; }
    pthread_mutex_unlock(&TL);
}
void nl_threads_line(double seconds, unsigned pictures) {
    char s[900]; size_t w = 0; double all = 0; s[0] = 0;
    pthread_mutex_lock(&TL);
    for (int i = 0; i < NTHREADS; i++) if (th[i].used) {
        const uint64_t t = cpu_ns(i), d = t > th[i].last ? t - th[i].last : 0; th[i].last = t;
        const double ms = (double)d / 1e6 / (pictures ? pictures : 1); all += (double)d / 1e9;
        if (ms >= 0.2 && w < sizeof s - 40) w += (size_t)snprintf(s + w, sizeof s - w, ", %s %.1f", th[i].name, ms);
    }
    pthread_mutex_unlock(&TL);
    if (!(seconds > 0)) return;
    if (w) fprintf(stderr, "native: threads: %.1f pictures a second; processor time a picture (ms)%s; %.2f cores busy\n", pictures / seconds, s, all / seconds);
    else fprintf(stderr, "native: threads: %.1f pictures a second\n", pictures / seconds);
}
