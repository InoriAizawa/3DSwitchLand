/* The Switch 2's side of the program (nx2.h). What was learned about the console is from the other ports that run on one
 * (WondersBeyond's Switch 2 version, FullDex), not from this program, which has not run on one yet (2027-01-01). */
#include "nx2.h"
#include <kaihen.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <switch.h>
#include <switch2/services/vi2.h>

/* ---- SDL's window without OpenGL ----
   devkitPro's SDL 2 makes an EGL surface for every window on the Switch and has no Vulkan. On the Switch 2 the one layer
   the screen shows takes one producer at a time, and that is Vulkan's swapchain. So SDL_egl.c's functions are these: SDL
   has its window (and with it touch, the keyboard and the events), and nothing is drawn through it. Defined here, the
   linker leaves the library's own SDL_egl.o out.
   SWITCH_CreateWindow refuses to go on while the video device's egl_data is NULL; where that lies in SDL's own structure is
   read off devkitPro's build of SDL 2.28.5 (ldr x0, [x0, #1552]): another version has to be looked at again. */
#if SDL_MAJOR_VERSION != 2 || SDL_MINOR_VERSION != 28 || SDL_PATCHLEVEL != 5
#error "another SDL 2: look up where SWITCH_CreateWindow reads egl_data from (objdump -d SDL_switchvideo.o) and change SDL_EGL_DATA_AT"
#endif
#define SDL_EGL_DATA_AT 1552
static int stand_in;   /* (any address but NULL) */
static void **egl_data(void *device) { return (void **)((char *)device + SDL_EGL_DATA_AT); }
int SDL_EGL_LoadLibrary(void *device, const char *path, void *display, int platform) { (void)path; (void)display; (void)platform; *egl_data(device) = &stand_in; return 0; }
int SDL_EGL_LoadLibraryOnly(void *device, const char *path) { (void)path; *egl_data(device) = &stand_in; return 0; }
void SDL_EGL_UnloadLibrary(void *device) { *egl_data(device) = NULL; }
void *SDL_EGL_CreateSurface(void *device, void *window) { (void)device; (void)window; return &stand_in; }
void SDL_EGL_DestroySurface(void *device, void *surface) { (void)device; (void)surface; }
void *SDL_EGL_CreateContext(void *device, void *surface) { (void)device; (void)surface; SDL_SetError("no OpenGL on the Switch 2"); return NULL; }
void SDL_EGL_DeleteContext(void *device, void *context) { (void)device; (void)context; }
int SDL_EGL_MakeCurrent(void *device, void *surface, void *context) { (void)device; (void)surface; (void)context; return 0; }
int SDL_EGL_SwapBuffers(void *device, void *surface) { (void)device; (void)surface; return 0; }
int SDL_EGL_SetSwapInterval(void *device, int interval) { (void)device; (void)interval; return 0; }
int SDL_EGL_GetSwapInterval(void *device) { (void)device; return 0; }
void *SDL_EGL_GetProcAddress(void *device, const char *name) { (void)device; (void)name; return NULL; }

/* SDL gives its window 1280x720 in the hand and 1920x1080 docked, and takes the system's window along: here both stay as
   nl_nx2_window made them. (--wrap: SDL_switchvideo.o's calls come here; the driver does not use either) */
Result __wrap_nwindowSetDimensions(NWindow *nw, u32 w, u32 h) { (void)nw; (void)w; (void)h; return 0; }
void __wrap_SDL_SetWindowSize(SDL_Window *w, int ww, int wh) { (void)w; (void)ww; (void)wh; }

/* ---- the screen ---- */

static int docked_was = -1;
void nl_nx2_window(void) {
    NWindow *w = nwindowGetDefault();
    const Result r = nwindowSetModeDimensions(w, NX2_W, NX2_H, NX2_W, NX2_H);
    if (R_FAILED(r)) fprintf(stderr, "nx2: the window's size could not be set (0x%x)\n", r);
    docked_was = appletGetOperationMode() == AppletOperationMode_Console;
    nl_nx2_rate(60);
}
void nl_nx2_rate(int fps) {
    static int was; if (fps == was) return;
    was = fps;
    /* up to 60: 60 a second on either screen, with which the system leaves the console's own at 60 Hz. Above: every refresh */
    const u32 at = fps > 60 ? 0 : 60;
    const Result r = nwindowSetFrameRates(nwindowGetDefault(), at, at, true);
    fprintf(stderr, "nx2: %s asked for (0x%x)\n", at ? "up to 60 pictures a second" : "the screen's highest refresh rate", r);
}
double nl_nx2_display_hz(void) {
    /* (a request to the system each time: once a quarter second is enough) */
    static u64 asked; static double hz;
    const u64 now = armGetSystemTick();
    if (asked && armTicksToNs(now - asked) < 250000000ull) return hz;
    asked = now;
    Vi2Display *d = NULL; u32 got = 0; bool vrr = false;
    if (R_FAILED(nwindowGetVi2Display(nwindowGetDefault(), &d)) || R_FAILED(vi2QueryDisplayRefreshRate(d, &got, &vrr)) || !got) return hz;
    if ((double)got != hz) fprintf(stderr, "nx2: the screen refreshes at %u Hz%s\n", got, vrr ? ", variable" : "");
    return hz = got;
}
SDL_bool nl_nx2_instance_extensions(unsigned *n, const char **names) {
    if (names && *n >= 2) { names[0] = VK_KHR_SURFACE_EXTENSION_NAME; names[1] = VK_NN_VI_SURFACE_EXTENSION_NAME; }
    *n = 2;
    return SDL_TRUE;
}
SDL_bool nl_nx2_surface(VkInstance inst, VkSurfaceKHR *surf) {
    const VkViSurfaceCreateInfoNN ci = { .sType = VK_STRUCTURE_TYPE_VI_SURFACE_CREATE_INFO_NN, .window = nwindowGetDefault() };
    const VkResult r = vkCreateViSurfaceNN(inst, &ci, NULL, surf);
    if (r == VK_SUCCESS) return SDL_TRUE;
    SDL_SetError("vkCreateViSurfaceNN failed (%d)", (int)r);
    return SDL_FALSE;
}
int nl_nx2_screen_changed(void) {
    const int now = appletGetOperationMode() == AppletOperationMode_Console;   /* (kept by SDL's look at the system's messages) */
    if (docked_was < 0) docked_was = now;
    if (now == docked_was) return 0;
    docked_was = now;
    return 1;
}
/* A layer belongs to the screen it was first shown on: let go of there and given to the one in use (as WondersBeyond does) */
void nl_nx2_screen_move(void) {
    NWindow *w = nwindowGetDefault(); Vi2Display *d = NULL; Vi2Layer *l = NULL;
    const char *step = "its layer";
    Result r = nwindowGetVi2Display(w, &d);
    if (R_SUCCEEDED(r)) r = nwindowGetVi2Layer(w, &l);
    if (R_SUCCEEDED(r)) {
        Vi2Endpoint end; vi2CreateEndpoint(&end, d, "default");
        step = "detach"; r = vi2DetachLayer(l);
        if (R_SUCCEEDED(r)) { step = "clear"; r = vi2ClearLayerSelection(&end); }
        if (R_SUCCEEDED(r)) { step = "attach"; r = vi2AttachLayer(l, d); }
        if (R_SUCCEEDED(r)) { step = "select"; r = vi2SelectLayer(l, &end); }
        vi2CloseEndpoint(&end);
    }
    if (R_FAILED(r)) fprintf(stderr, "nx2: the picture could not go to the other screen (%s: 0x%x)\n", step, r);
    else fprintf(stderr, "nx2: the console is now %s: the picture went there\n", docked_was ? "docked" : "in the hand");
}

/* ---- main's stack ----
   The loader runs a program on its own main thread, whose stack is made for a menu. Vulkan's driver compiles shaders on the
   thread that asks for them, which takes several MiB. So main goes on with a stack from the heap; it is the same thread. */
__asm__(
    ".section .text.nx2_call_on,\"ax\",%progbits\n"
    ".type nx2_call_on,%function\n"
    "nx2_call_on:\n"                          /* (fn, argc, argv, the new stack's top) */
    "  .cfi_startproc\n"
    "  stp x29, x30, [sp, #-32]!\n"
    "  .cfi_def_cfa_offset 32\n  .cfi_offset 29, -32\n  .cfi_offset 30, -24\n"
    "  str x19, [sp, #16]\n"
    "  .cfi_offset 19, -16\n"
    "  mov x29, sp\n"
    "  mov x19, sp\n"
    "  .cfi_def_cfa 19, 32\n"                 /* (x19 is kept by whatever is called) */
    "  mov x4, x0\n"
    "  mov sp, x3\n"
    "  mov w0, w1\n"
    "  mov x1, x2\n"
    "  blr x4\n"
    "  mov sp, x19\n"
    "  ldr x19, [sp, #16]\n"
    "  ldp x29, x30, [sp], #32\n"
    "  .cfi_def_cfa 31, 0\n  .cfi_restore 19\n  .cfi_restore 29\n  .cfi_restore 30\n"
    "  ret\n"
    "  .cfi_endproc\n"
    ".size nx2_call_on,.-nx2_call_on\n"
    ".text\n");
extern int nx2_call_on(int (*fn)(int, char **), int argc, char **argv, void *top);
int nl_nx2_on_stack(int (*fn)(int, char **), int argc, char **argv, size_t bytes) {
    char *stack = aligned_alloc(0x1000, bytes);
    return stack ? nx2_call_on(fn, argc, argv, stack + bytes) : fn(argc, argv);
}

/* ---- the log's start ---- */

static _Atomic int start_over;
int nl_nx2_starting(void) {
    static _Atomic u64 t0;
    if (start_over) return 0;
    const u64 now = armGetSystemTick(); u64 first = 0;
    if (atomic_compare_exchange_strong(&t0, &first, now) || armTicksToNs(now - first) < 60000000000ull) return 1;
    start_over = 1;
    return 0;
}
void nl_nx2_start_over(void) {
    if (!atomic_exchange(&start_over, 1)) fprintf(stderr, "nx2: the start is over: the log goes to the SD card beside the game from here on\n");
}
void nl_nx2_step(const char *what) {
    static const char *_Atomic told[256]; static _Atomic unsigned n;
    if (!nl_nx2_starting()) return;
    for (unsigned i = 0, k = n; i < k && i < 256; i++) if (told[i] == what) return;
    const unsigned at = atomic_fetch_add(&n, 1);
    if (at >= 256) return;
    told[at] = what;
    fprintf(stderr, "start: %s\n", what);
    fflush(stderr);
}

void nl_nx2_loader_text(char *out, size_t n) {
    out[0] = 0;
    Service ro, hen; HenStatus st; memset(&st, 0, sizeof st);
    if (R_FAILED(kaihenGetRoSession(&ro))) { snprintf(out, n, "a loader without kaiHEN's session"); return; }
    const Result r = kaihenOpenHomebrewSession(&ro, &hen);
    if (R_FAILED(r)) { snprintf(out, n, "kaiHEN did not answer (0x%x)", r); return; }
    if (R_SUCCEEDED(henGetStatus(&hen, &st))) snprintf(out, n, "kaiHEN, protocol %u (this program knows %u)", (unsigned)st.protocol_version, (unsigned)HEN_PROTOCOL_VERSION);
    serviceClose(&hen);
}
