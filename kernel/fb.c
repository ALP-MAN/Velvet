/* kernel/fb.c - Velvet 1.0 Double-Buffered 2D Rasterizer & Framebuffer Driver */
#include "../include/fb.h"

#define FB_MAX_WIDTH  1920
#define FB_MAX_HEIGHT 1200

static uint32_t g_backbuffer[FB_MAX_WIDTH * FB_MAX_HEIGHT];
static velvet_framebuffer_t g_fb = { 0 };

static uint32_t cursor_bg[16][16];
static int32_t  prev_cx = -1;
static int32_t  prev_cy = -1;

void fb_init(uint32_t* base, uint32_t width, uint32_t height, uint32_t pixels_per_scan, int is_bgr) {
    g_fb.base = base;
    g_fb.width = (width > FB_MAX_WIDTH) ? FB_MAX_WIDTH : width;
    g_fb.height = (height > FB_MAX_HEIGHT) ? FB_MAX_HEIGHT : height;
    g_fb.pixels_per_scan = pixels_per_scan;
    g_fb.is_bgr = is_bgr;
    g_fb.back = g_backbuffer;
    prev_cx = -1;
    prev_cy = -1;
}

int fb_is_available(void) {
    return (g_fb.base != 0 && g_fb.back != 0 && g_fb.width > 0 && g_fb.height > 0);
}

uint32_t fb_get_width(void) { return g_fb.width; }
uint32_t fb_get_height(void) { return g_fb.height; }

static inline uint32_t pack_color(uint32_t argb) {
    if (g_fb.is_bgr) {
        return (argb & 0x00FFFFFF);
    }
    else {
        uint32_t r = (argb >> 16) & 0xFF;
        uint32_t g = (argb >> 8) & 0xFF;
        uint32_t b = argb & 0xFF;
        return (b << 16) | (g << 8) | r;
    }
}

void fb_put_pixel(uint32_t x, uint32_t y, uint32_t argb_color) {
    if (!g_fb.back || x >= g_fb.width || y >= g_fb.height) return;
    g_fb.back[y * g_fb.width + x] = pack_color(argb_color);
}

void fb_fill_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t argb_color) {
    if (!g_fb.back || x >= g_fb.width || y >= g_fb.height) return;
    uint32_t max_x = (x + w > g_fb.width) ? g_fb.width : (x + w);
    uint32_t max_y = (y + h > g_fb.height) ? g_fb.height : (y + h);
    uint32_t raw = pack_color(argb_color);

    for (uint32_t py = y; py < max_y; py++) {
        uint32_t* row = &g_fb.back[py * g_fb.width];
        for (uint32_t px = x; px < max_x; px++) {
            row[px] = raw;
        }
    }
}

void fb_draw_border(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t thickness, uint32_t argb_color) {
    fb_fill_rect(x, y, w, thickness, argb_color);
    fb_fill_rect(x, y + h - thickness, w, thickness, argb_color);
    fb_fill_rect(x, y, thickness, h, argb_color);
    fb_fill_rect(x + w - thickness, y, thickness, h, argb_color);
}

static const uint8_t cursor_bitmap[16][16] = {
    { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
    { 1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
    { 1,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0 },
    { 1,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0 },
    { 1,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0 },
    { 1,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0 },
    { 1,2,2,2,2,2,1,0,0,0,0,0,0,0,0,0 },
    { 1,2,2,2,2,2,2,1,0,0,0,0,0,0,0,0 },
    { 1,2,2,2,2,2,2,2,1,0,0,0,0,0,0,0 },
    { 1,2,2,2,2,2,1,1,1,1,0,0,0,0,0,0 },
    { 1,2,2,1,2,2,1,0,0,0,0,0,0,0,0,0 },
    { 1,2,1,0,1,2,2,1,0,0,0,0,0,0,0,0 },
    { 1,1,0,0,1,2,2,1,0,0,0,0,0,0,0,0 },
    { 0,0,0,0,0,1,2,2,1,0,0,0,0,0,0,0 },
    { 0,0,0,0,0,1,2,2,1,0,0,0,0,0,0,0 },
    { 0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0 }
};

uint32_t fb_get_pixel(uint32_t x, uint32_t y) {
    if (!g_fb.back || x >= g_fb.width || y >= g_fb.height) return 0;
    uint32_t raw = g_fb.back[y * g_fb.width + x];
    if (g_fb.is_bgr) return (0xFF000000 | raw);
    uint32_t r = raw & 0xFF;
    uint32_t g = (raw >> 8) & 0xFF;
    uint32_t b = (raw >> 16) & 0xFF;
    return 0xFF000000 | (r << 16) | (g << 8) | b;
}

void fb_swap_buffers(void) {
    if (!fb_is_available()) return;
    for (uint32_t y = 0; y < g_fb.height; y++) {
        uint32_t* dst = &g_fb.base[y * g_fb.pixels_per_scan];
        const uint32_t* src = &g_fb.back[y * g_fb.width];
        for (uint32_t x = 0; x < g_fb.width; x++) {
            dst[x] = src[x];
        }
    }
    /* Tam ekran yenilendigi icin eski imlec kaydini sifirla */
    prev_cx = -1;
    prev_cy = -1;
}

void fb_update_cursor(int32_t x, int32_t y) {
    if (!fb_is_available()) return;

    /* 1. Eski konumdaki arka plani hem backbuffer hem VRAM uzerinde geri yukle */
    if (prev_cx >= 0 && prev_cy >= 0) {
        for (int r = 0; r < 16; r++) {
            for (int c = 0; c < 16; c++) {
                if (cursor_bitmap[r][c] != 0) {
                    uint32_t px = (uint32_t)(prev_cx + c);
                    uint32_t py = (uint32_t)(prev_cy + r);
                    if (px < g_fb.width && py < g_fb.height) {
                        uint32_t raw = pack_color(cursor_bg[r][c]);
                        g_fb.back[py * g_fb.width + px] = raw;
                        g_fb.base[py * g_fb.pixels_per_scan + px] = raw;
                    }
                }
            }
        }
    }

    /* 2. Yeni konumun arka planini kaydet ve imleci hem backbuffer hem VRAM'e ciz */
    for (int r = 0; r < 16; r++) {
        for (int c = 0; c < 16; c++) {
            if (cursor_bitmap[r][c] != 0) {
                uint32_t px = (uint32_t)(x + c);
                uint32_t py = (uint32_t)(y + r);
                if (px < g_fb.width && py < g_fb.height) {
                    cursor_bg[r][c] = fb_get_pixel(px, py);
                    uint32_t col = (cursor_bitmap[r][c] == 1) ? 0xFFF5F2EB : 0xFFE6B86A;
                    uint32_t raw = pack_color(col);
                    g_fb.back[py * g_fb.width + px] = raw;
                    g_fb.base[py * g_fb.pixels_per_scan + px] = raw;
                }
            }
        }
    }
    prev_cx = x;
    prev_cy = y;
}