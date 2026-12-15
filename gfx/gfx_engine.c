/* gfx/gfx_engine.c - Velvet 1.0 Beta 3 Hardware-Independent 2D Rasterizer */
#include "../include/gfx.h"
#include "../include/fb.h"
#include "../include/arch.h"
#include "wallpaper_data.h"

void gfx_init(void) {
    const char *msg = "[GFX] Velvet 2D Grafik Motoru (Liquid Glass & Wallpaper) aktif.\n";
    while (*msg) arch_serial_putc(*msg++);
}

uint32_t gfx_blend_color(uint32_t bg, uint32_t fg, uint8_t alpha) {
    if (alpha == 255) return fg;
    if (alpha == 0)   return bg;

    uint32_t inv = 255 - alpha;
    uint32_t r = (((fg >> 16) & 0xFF) * alpha + ((bg >> 16) & 0xFF) * inv) >> 8;
    uint32_t g = (((fg >> 8)  & 0xFF) * alpha + ((bg >> 8)  & 0xFF) * inv) >> 8;
    uint32_t b = ((fg & 0xFF)         * alpha + (bg & 0xFF)         * inv) >> 8;

    return 0xFF000000 | (r << 16) | (g << 8) | b;
}

void gfx_fill_rect_alpha(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t color, uint8_t alpha) {
    if (!fb_is_available()) return;
    for (uint32_t row = 0; row < h; row++) {
        for (uint32_t col = 0; col < w; col++) {
            uint32_t bg = fb_get_pixel(x + col, y + row);
            fb_put_pixel(x + col, y + row, gfx_blend_color(bg, color, alpha));
        }
    }
}

void gfx_fill_gradient_v(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t top_color, uint32_t bottom_color) {
    if (!fb_is_available() || h == 0) return;
    for (uint32_t row = 0; row < h; row++) {
        uint8_t ratio = (uint8_t)((row * 255) / (h > 1 ? h - 1 : 1));
        uint32_t line_col = gfx_blend_color(top_color, bottom_color, ratio);
        fb_fill_rect(x, y + row, w, 1, line_col);
    }
}

void gfx_fill_round_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t radius, uint32_t color) {
    if (!fb_is_available() || w == 0 || h == 0) return;
    if (radius * 2 > w) radius = w / 2;
    if (radius * 2 > h) radius = h / 2;

    fb_fill_rect(x, y + radius, w, h - 2 * radius, color);
    fb_fill_rect(x + radius, y, w - 2 * radius, radius, color);
    fb_fill_rect(x + radius, y + h - radius, w - 2 * radius, radius, color);

    int32_t r = (int32_t)radius;
    for (int32_t dy = 0; dy < r; dy++) {
        for (int32_t dx = 0; dx < r; dx++) {
            int32_t dist_x = r - dx - 1;
            int32_t dist_y = r - dy - 1;
            if (dist_x * dist_x + dist_y * dist_y <= r * r) {
                fb_put_pixel(x + dx, y + dy, color);
                fb_put_pixel(x + w - 1 - dx, y + dy, color);
                fb_put_pixel(x + dx, y + h - 1 - dy, color);
                fb_put_pixel(x + w - 1 - dx, y + h - 1 - dy, color);
            }
        }
    }
}

void gfx_draw_round_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t radius, uint32_t color) {
    if (!fb_is_available() || w < 2 || h < 2) return;
    if (radius * 2 > w) radius = w / 2;
    if (radius * 2 > h) radius = h / 2;

    fb_fill_rect(x + radius, y, w - 2 * radius, 1, color);
    fb_fill_rect(x + radius, y + h - 1, w - 2 * radius, 1, color);
    fb_fill_rect(x, y + radius, 1, h - 2 * radius, color);
    fb_fill_rect(x + w - 1, y + radius, 1, h - 2 * radius, color);

    int32_t r = (int32_t)radius;
    for (int32_t dy = 0; dy < r; dy++) {
        for (int32_t dx = 0; dx < r; dx++) {
            int32_t dist_x = r - dx - 1;
            int32_t dist_y = r - dy - 1;
            int32_t d2 = dist_x * dist_x + dist_y * dist_y;
            if (d2 <= r * r && d2 >= (r - 1) * (r - 1)) {
                fb_put_pixel(x + dx, y + dy, color);
                fb_put_pixel(x + w - 1 - dx, y + dy, color);
                fb_put_pixel(x + dx, y + h - 1 - dy, color);
                fb_put_pixel(x + w - 1 - dx, y + h - 1 - dy, color);
            }
        }
    }
}

void gfx_draw_line(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint32_t color) {
    if (!fb_is_available()) return;
    int32_t dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int32_t sx = (x0 < x1) ? 1 : -1;
    int32_t dy = (y1 > y0) ? (y0 - y1) : (y1 - y0);
    int32_t sy = (y0 < y1) ? 1 : -1;
    int32_t err = dx + dy;

    while (1) {
        if (x0 >= 0 && y0 >= 0) fb_put_pixel((uint32_t)x0, (uint32_t)y0, color);
        if (x0 == x1 && y0 == y1) break;
        int32_t e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

static inline uint32_t wp_unpack_rgb565(uint16_t c) {
    uint32_t r = ((c >> 11) & 0x1F) * 255 / 31;
    uint32_t g = ((c >> 5)  & 0x3F) * 255 / 63;
    uint32_t b = (c & 0x1F)         * 255 / 31;
    return 0xFF000000 | (r << 16) | (g << 8) | b;
}

void gfx_draw_wallpaper(int mode) {
    if (!fb_is_available() || mode == 0) return;

    uint32_t sw = fb_get_width();
    uint32_t sh = fb_get_height();

    for (uint32_t y = 0; y < sh; y++) {
        uint32_t fy = (y * (WP_HEIGHT - 1) * 256) / (sh > 1 ? sh - 1 : 1);
        uint32_t y0 = fy >> 8;
        uint32_t y1 = (y0 + 1 < WP_HEIGHT) ? (y0 + 1) : y0;
        uint8_t  wy = (uint8_t)(fy & 0xFF);

        const uint16_t *wp_src = (mode == 2) ? g_wp_geometrik : g_wp_bogazici; const uint16_t *row0 = &wp_src[y0 * WP_WIDTH]; const uint16_t *row1 = &wp_src[y1 * WP_WIDTH];

        for (uint32_t x = 0; x < sw; x++) {
            uint32_t fx = (x * (WP_WIDTH - 1) * 256) / (sw > 1 ? sw - 1 : 1);
            uint32_t x0 = fx >> 8;
            uint32_t x1 = (x0 + 1 < WP_WIDTH) ? (x0 + 1) : x0;
            uint8_t  wx = (uint8_t)(fx & 0xFF);

            uint32_t c00 = wp_unpack_rgb565(row0[x0]);
            uint32_t c10 = wp_unpack_rgb565(row0[x1]);
            uint32_t c01 = wp_unpack_rgb565(row1[x0]);
            uint32_t c11 = wp_unpack_rgb565(row1[x1]);

            uint32_t top = gfx_blend_color(c00, c10, wx);
            uint32_t bot = gfx_blend_color(c01, c11, wx);
            fb_put_pixel(x, y, gfx_blend_color(top, bot, wy));
        }
    }
}

