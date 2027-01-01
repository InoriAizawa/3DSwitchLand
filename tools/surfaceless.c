/* PC test only: an EGL surface can be current in one thread; a second one asking for it gets no surface, as on the Switch */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
typedef unsigned (*Make)(void *, void *, void *, void *);
typedef void (*Fn)(void);
static Make real;
static unsigned make(void *d, void *dr, void *rd, void *c) {
    if (real(d, dr, rd, c)) return 1;
    const unsigned r = c ? real(d, NULL, NULL, c) : 0; fprintf(stderr, "surfaceless: a context without a surface: %s\n", r ? "ok" : "failed"); return r;
}
unsigned eglMakeCurrent(void *d, void *dr, void *rd, void *c) { if (!real) real = (Make)dlsym(RTLD_NEXT, "eglMakeCurrent"); return make(d, dr, rd, c); }
void *dlsym(void *h, const char *n) {
    static void *(*ds)(void *, const char *); if (!ds) ds = (void *(*)(void *, const char *))dlvsym(RTLD_NEXT, "dlsym", "GLIBC_2.2.5");
    void *p = ds(h, n); if (p && !strcmp(n, "eglMakeCurrent") && h != RTLD_NEXT) { real = (Make)p; return (void *)make; } return p;
}
