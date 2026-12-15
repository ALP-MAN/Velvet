/* include/fb.h - Velvet 1.0 Double-Buffered Framebuffer Interface */
#ifndef VELVET_FB_H
#define VELVET_FB_H

#include <stdint.h>

typedef struct {
    uint32_t* base;             /* On tampon: Gercek ekran bellegi (VRAM) */
    uint32_t* back;             /* Arka tampon: RAM uzerindeki cizim alani */
    uint32_t  width;
    uint32_t  height;
    uint32_t  pixels_per_scan;
    int       is_bgr;
} velvet_framebuffer_t;

void fb_init(uint32_t* base, uint32_t width, uint32_t height, uint32_t pixels_per_scan, int is_bgr);
int  fb_is_available(void);
uint32_t fb_get_width(void);
uint32_t fb_get_height(void);

void fb_put_pixel(uint32_t x, uint32_t y, uint32_t argb_color);
void fb_fill_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t argb_color);
void fb_draw_border(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t thickness, uint32_t argb_color);
uint32_t fb_get_pixel(uint32_t x, uint32_t y);
void fb_update_cursor(int32_t x, int32_t y);
void fb_swap_buffers(void);

#endif