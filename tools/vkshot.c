/* PC test only: the Vulkan renderer without a window, as on the Switch 2 (SDL's window there is no Vulkan window, and the
 * surface is made beside it: runtime/nx2.c). Preloaded, SDL's Vulkan functions give a headless surface of 1920x1080, each
 * present takes until the next 1/60 s (FIFO), and VKSHOT=<s>,<s>,... writes the picture shown then to VKSHOT_OUT-<s>.ppm;
 * VKSHOT_BURST=<n>: that one and the next ones, n in all (-<s>-<i>.ppm), to find the same moment in two runs.
 *   gcc -O2 -shared -fPIC -o vkshot.so tools/vkshot.c -ldl $(sdl2-config --cflags) */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <vulkan/vulkan.h>
#include <SDL.h>
#define W 1920
#define H 1080
#define REAL(name) ((__typeof__(&name))dlsym(RTLD_NEXT, #name))
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double)t.tv_sec + (double)t.tv_nsec * 1e-9; }
SDL_Window *SDL_CreateWindow(const char *t, int x, int y, int w, int h, Uint32 f) { (void)w; (void)h; return REAL(SDL_CreateWindow)(t, x, y, W, H, f & ~(Uint32)SDL_WINDOW_VULKAN); }
SDL_bool SDL_Vulkan_GetInstanceExtensions(SDL_Window *w, unsigned *n, const char **names) {
    (void)w; if (names && *n >= 2) { names[0] = "VK_KHR_surface"; names[1] = "VK_EXT_headless_surface"; } *n = 2; return SDL_TRUE;
}
void SDL_Vulkan_GetDrawableSize(SDL_Window *w, int *a, int *b) { (void)w; if (a) *a = W; if (b) *b = H; }
SDL_bool SDL_Vulkan_CreateSurface(SDL_Window *w, VkInstance i, VkSurfaceKHR *s) {
    (void)w; PFN_vkCreateHeadlessSurfaceEXT f = (PFN_vkCreateHeadlessSurfaceEXT)vkGetInstanceProcAddr(i, "vkCreateHeadlessSurfaceEXT");
    const VkHeadlessSurfaceCreateInfoEXT ci = { .sType = VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT };
    return f && f(i, &ci, NULL, s) == VK_SUCCESS;
}
static VkPhysicalDevice phys; static VkDevice dev; static uint32_t fam; static VkImage images[8]; static VkFormat format;
static VkBuffer buf; static VkDeviceMemory mem; static uint8_t *px; static VkCommandBuffer cb; static VkFence fence;
VkResult vkCreateDevice(VkPhysicalDevice p, const VkDeviceCreateInfo *c, const VkAllocationCallbacks *a, VkDevice *d) {
    const VkResult r = REAL(vkCreateDevice)(p, c, a, d); phys = p; dev = *d; fam = c->pQueueCreateInfos[0].queueFamilyIndex; return r;
}
VkResult vkCreateSwapchainKHR(VkDevice d, const VkSwapchainCreateInfoKHR *c, const VkAllocationCallbacks *a, VkSwapchainKHR *s) {
    VkSwapchainCreateInfoKHR x = *c; x.imageUsage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT; x.imageExtent = (VkExtent2D){ W, H }; format = c->imageFormat;
    const VkResult r = REAL(vkCreateSwapchainKHR)(d, &x, a, s); uint32_t n = 8;
    fprintf(stderr, "vkshot: a swapchain: %ux%u, format %d, present mode %d (%d)\n", c->imageExtent.width, c->imageExtent.height, (int)format, (int)c->presentMode, (int)r);
    if (r == VK_SUCCESS) vkGetSwapchainImagesKHR(d, *s, &n, images);
    return r;
}
static void save(const uint8_t *from, const char *name) {
    FILE *f = fopen(name, "wb"); if (!f) return;
    fprintf(f, "P6 %d %d 255\n", W, H); static uint8_t row[W * 3]; const int bgr = format == VK_FORMAT_B8G8R8A8_UNORM || format == VK_FORMAT_B8G8R8A8_SRGB;
    for (int y = 0; y < H; y++) { for (int i = 0; i < W; i++) { const uint8_t *p = from + 4 * ((size_t)y * W + (size_t)i); row[3 * i] = p[bgr ? 2 : 0]; row[3 * i + 1] = p[1]; row[3 * i + 2] = p[bgr ? 0 : 2]; } fwrite(row, 1, sizeof row, f); }
    fclose(f); fprintf(stderr, "vkshot: %s\n", name);
}
static void copy(VkQueue q, uint32_t at, const VkPresentInfoKHR *pi, uint8_t *to) {
    if (!buf) {
        const VkBufferCreateInfo bi = { .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = W * H * 4, .usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT };
        vkCreateBuffer(dev, &bi, NULL, &buf); VkMemoryRequirements mr; vkGetBufferMemoryRequirements(dev, buf, &mr);
        VkPhysicalDeviceMemoryProperties mp; vkGetPhysicalDeviceMemoryProperties(phys, &mp); uint32_t t = 0;
        while (t < mp.memoryTypeCount && !((mr.memoryTypeBits >> t & 1) && (mp.memoryTypes[t].propertyFlags & 14) == 14)) t++;
        const VkMemoryAllocateInfo ai = { .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .allocationSize = mr.size, .memoryTypeIndex = t };
        vkAllocateMemory(dev, &ai, NULL, &mem); vkBindBufferMemory(dev, buf, mem, 0); vkMapMemory(dev, mem, 0, VK_WHOLE_SIZE, 0, (void **)&px);
        VkCommandPool pool; const VkCommandPoolCreateInfo pc = { .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT, .queueFamilyIndex = fam };
        vkCreateCommandPool(dev, &pc, NULL, &pool);
        const VkCommandBufferAllocateInfo ca = { .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = pool, .commandBufferCount = 1 };
        vkAllocateCommandBuffers(dev, &ca, &cb); const VkFenceCreateInfo fi = { .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO }; vkCreateFence(dev, &fi, NULL, &fence);
    }
    const VkCommandBufferBeginInfo b = { .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO }; vkBeginCommandBuffer(cb, &b);
    VkImageMemoryBarrier m = { .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER, .srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT, .dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT, .oldLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
        .newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .image = images[at], .subresourceRange = { 1, 0, 1, 0, 1 } };
    vkCmdPipelineBarrier(cb, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, NULL, 0, NULL, 1, &m);
    const VkBufferImageCopy c = { .imageSubresource = { 1, 0, 0, 1 }, .imageExtent = { W, H, 1 } };
    vkCmdCopyImageToBuffer(cb, images[at], VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, buf, 1, &c);
    m.oldLayout = m.newLayout; m.newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR; m.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT; m.dstAccessMask = 0;
    vkCmdPipelineBarrier(cb, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, NULL, 0, NULL, 1, &m);
    vkEndCommandBuffer(cb);
    const VkPipelineStageFlags st = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
    const VkSubmitInfo s = { .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO, .waitSemaphoreCount = pi->waitSemaphoreCount, .pWaitSemaphores = pi->pWaitSemaphores, .pWaitDstStageMask = &st,
        .commandBufferCount = 1, .pCommandBuffers = &cb, .signalSemaphoreCount = pi->waitSemaphoreCount, .pSignalSemaphores = pi->pWaitSemaphores };
    REAL(vkQueueSubmit)(q, 1, &s, fence); vkWaitForFences(dev, 1, &fence, 1, ~0ull); vkResetFences(dev, 1, &fence);
    memcpy(to, px, W * H * 4);
}
VkResult vkQueuePresentKHR(VkQueue q, const VkPresentInfoKHR *pi) {
    static double t0, next; static const char *list; static int started;
    if (!started) { started = 1; t0 = now(); list = getenv("VKSHOT"); }
    if (list && *list) {
        char *end; const double at = strtod(list, &end);
        static uint8_t *kept[64]; static int have, want;
        if (!want) { want = getenv("VKSHOT_BURST") ? atoi(getenv("VKSHOT_BURST")) : 1; if (want < 1) want = 1; if (want > 64) want = 64; }
        if (now() - t0 >= at) {
            if (!kept[have]) kept[have] = malloc(W * H * 4);
            copy(q, pi->pImageIndices[0], pi, kept[have]);
            if (++have == want) {
                for (int i = 0; i < want; i++) {
                    char name[300]; const char *out = getenv("VKSHOT_OUT") ? getenv("VKSHOT_OUT") : "vkshot";
                    if (want > 1) snprintf(name, sizeof name, "%s-%03.0f-%02d.ppm", out, at, i); else snprintf(name, sizeof name, "%s-%03.0f.ppm", out, at);
                    save(kept[i], name);
                }
                have = 0; list = *end ? end + 1 : end;
            }
        }
    }
    const double t = now(); if (next < t) next = t; else { const double d = next - t; struct timespec s = { (time_t)d, (long)((d - (double)(time_t)d) * 1e9) }; nanosleep(&s, NULL); }
    next += 1 / 60.0;
    return REAL(vkQueuePresentKHR)(q, pi);
}
