/* The Switch 2's own side of the program (nx2.c), beside what it shares with the Switch 1 (nx.c). Built with libounce in
 * place of libnx and OunceVK's Vulkan driver in place of Mesa's OpenGL; kaiHEN's homebrew loader starts it. */
#pragma once
#ifdef __SWITCH2__
#include <stddef.h>
#include <stdint.h>
#include <vulkan/vulkan.h>
#include <SDL.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The screen: the picture is 1920x1080 in the hand and docked, so the swapchain always fits */
#define NX2_W 1920
#define NX2_H 1080
/* Before SDL's window is made: the size, and a picture at most `fps` times a second */
void nl_nx2_window(void);
/* What SDL's Vulkan functions would do (its Switch part has none): the instance's extensions, the window's surface, its size */
SDL_bool nl_nx2_instance_extensions(unsigned *n, const char **names);
SDL_bool nl_nx2_surface(VkInstance inst, VkSurfaceKHR *surf);
#define SDL_Vulkan_GetInstanceExtensions(win, n, names) nl_nx2_instance_extensions(n, names)
#define SDL_Vulkan_GetDrawableSize(win, w, h) SDL_GetWindowSize(win, w, h)
#define SDL_Vulkan_CreateSurface(win, inst, surf) nl_nx2_surface(inst, surf)
/* The frame rate wanted: above 60 the screen is asked for 120 Hz */
void nl_nx2_rate(int fps);
/* The screen's refresh rate now, in hertz (0: not known) */
double nl_nx2_display_hz(void);
/* 1 once after the console went into its dock or out: the picture still belongs to the other screen. nl_nx2_screen_move,
   from the thread that presents and with nothing in flight, takes it there */
int  nl_nx2_screen_changed(void);
void nl_nx2_screen_move(void);
/* main, run on a stack of its own of `bytes` (the loader's main thread has too little for the driver's shader compiler) */
int  nl_nx2_on_stack(int (*fn)(int, char **), int argc, char **argv, size_t bytes);
/* The start: until 300 pictures were shown or a minute is over. The log then waits for the SD card at each line (nx.c), and
   names each step of the start once before it is taken (main.c stage_set): a crash on the Switch 2 ends the program at
   once, without a word of its own */
int  nl_nx2_starting(void);
void nl_nx2_start_over(void);
void nl_nx2_step(const char *what);
/* kaiHEN's version for the log's first lines, "" when it does not say */
void nl_nx2_loader_text(char *out, size_t n);

#ifdef __cplusplus
}
#endif
#endif
