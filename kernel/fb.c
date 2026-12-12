/* kernel/fb.c - Velvet 1.0 2D Software Rasterizer & Framebuffer Driver */
#include "../include/fb.h"

static velvet_framebuffer_t g_fb = { 0 };

void fb_init(uint32_t* base, uint32_t width, uint32_t height, uint32_t pixels_per_scan, int is_bgr) {
    g_fb.base = base;
    g_fb.width = width;
    g_fb.height = height;
    g_fb.pixels_per_scan = pixels_per_scan;
    g_fb.is_bgr = is_bgr;
}

int fb_is_available(void) {
    return (g_fb.base != 0 && g_fb.width > 0 && g_fb.height > 0);
}

uint32_t fb_get_width(void) { return g_fb.width; }
uint32_t fb_get_height(void) { return g_fb.height; }

static inline uint32_t pack_color(uint32_t argb) {
    if (g_fb.is_bgr) {
        /* UEFI BGRX formati (0x00RRGGBB zaten bellekte B-G-R-0 olarak dizilir) */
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
    if (!g_fb.base || x >= g_fb.width || y >= g_fb.height) return;
    g_fb.base[y * g_fb.pixels_per_scan + x] = pack_color(argb_color);
}

void fb_fill_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t argb_color) {
    if (!g_fb.base || x >= g_fb.width || y >= g_fb.height) return;
    uint32_t max_x = (x + w > g_fb.width) ? g_fb.width : (x + w);
    uint32_t max_y = (y + h > g_fb.height) ? g_fb.height : (y + h);
    uint32_t raw = pack_color(argb_color);

    for (uint32_t py = y; py < max_y; py++) {
        uint32_t* row = &g_fb.base[py * g_fb.pixels_per_scan];
        for (uint32_t px = x; px < max_x; px++) {
            row[px] = raw;
        }
    }
}

void fb_draw_border(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t thickness, uint32_t argb_color) {
    fb_fill_rect(x, y, w, thickness, argb_color);                     /* Ust */
    fb_fill_rect(x, y + h - thickness, w, thickness, argb_color);     /* Alt */
    fb_fill_rect(x, y, thickness, h, argb_color);                     /* Sol */
    fb_fill_rect(x + w - thickness, y, thickness, h, argb_color);     /* Sag */
}

static uint32_t cursor_bg[16][16];
static int32_t  prev_cx = -1;
static int32_t  prev_cy = -1;

/* 16x16 Modern Ok Imleci (1 = Beyaz Cerceve, 2 = Kadikoy Kehribar Dolgu) */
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
    if (!g_fb.base || x >= g_fb.width || y >= g_fb.height) return 0;
    uint32_t raw = g_fb.base[y * g_fb.pixels_per_scan + x];
    if (g_fb.is_bgr) return (0xFF000000 | raw);
    uint32_t r = raw & 0xFF;
    uint32_t g = (raw >> 8) & 0xFF;
    uint32_t b = (raw >> 16) & 0xFF;
    return 0xFF000000 | (r << 16) | (g << 8) | b;
}

void fb_update_cursor(int32_t x, int32_t y) {
    if (!fb_is_available()) return;

    /* 1. Eski konumdaki arka plani geri yukle */
    if (prev_cx >= 0 && prev_cy >= 0) {
        for (int r = 0; r < 16; r++) {
            for (int c = 0; c < 16; c++) {
                if (cursor_bitmap[r][c] != 0) {
                    fb_put_pixel((uint32_t)(prev_cx + c), (uint32_t)(prev_cy + r), cursor_bg[r][c]);
                }
            }
        }
    }

    /* 2. Yeni konumun arka planini kaydet ve imleci ciz */
    for (int r = 0; r < 16; r++) {
        for (int c = 0; c < 16; c++) {
            if (cursor_bitmap[r][c] != 0) {
                cursor_bg[r][c] = fb_get_pixel((uint32_t)(x + c), (uint32_t)(y + r));
                uint32_t col = (cursor_bitmap[r][c] == 1) ? 0xFFF5F2EB : 0xFFE6B86A;
                fb_put_pixel((uint32_t)(x + c), (uint32_t)(y + r), col);
            }
        }
    }
    prev_cx = x;
    prev_cy = y;
}