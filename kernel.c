#include <stdint.h>

struct multiboot_info {
    uint32_t flags;
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch;
    uint32_t framebuffer_width;
    uint32_t framebuffer_height;
    uint8_t  framebuffer_bpp;
};

void kernel_main(struct multiboot_info *mb_info) {
    if (!(mb_info->flags & (1 << 12))) while(1);
    uint32_t *fb = (uint32_t*)(uint64_t)mb_info->framebuffer_addr;
    uint32_t w = mb_info->framebuffer_width;
    uint32_t h = mb_info->framebuffer_height;
    uint32_t pitch = mb_info->framebuffer_pitch / 4;

    for (uint32_t y = 0; y < h; y++)
        for (uint32_t x = 0; x < w; x++)
            fb[y * pitch + x] = 0xFF0000;

    for (uint32_t y = h/2-50; y < h/2+50; y++)
        for (uint32_t x = w/2-100; x < w/2+100; x++)
            fb[y * pitch + x] = 0xFFFFFF;

    while(1);
}