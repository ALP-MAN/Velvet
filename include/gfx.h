/* include/gfx.h - Velvet 1.0 Beta 3 2D Graphics Engine API */
#ifndef VELVET_GFX_H
#define VELVET_GFX_H

#include <stdint.h>

void gfx_init(void);
uint32_t gfx_blend_color(uint32_t bg, uint32_t fg, uint8_t alpha);
void gfx_fill_rect_alpha(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t color, uint8_t alpha);
void gfx_fill_gradient_v(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t top_color, uint32_t bottom_color);
void gfx_fill_round_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t radius, uint32_t color);
void gfx_draw_round_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t radius, uint32_t color);
void gfx_draw_line(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint32_t color);
void gfx_draw_wallpaper(int mode);

#endif