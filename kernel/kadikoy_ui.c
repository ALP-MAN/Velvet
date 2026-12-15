/* kernel/kadikoy_ui.c - Kadikoy Tasarim Dili & Velvet 1.0 Beta 3 (Wallpaper + Live Themes) */
#include "../include/arch.h"
#include "../include/kadikoy_ui.h"
#include "../include/fb.h"
#include "../include/font.h"
#include "../include/gfx.h"

#define WIN_STATE_OPEN      0
#define WIN_STATE_MINIMIZED 1
#define WIN_STATE_CLOSED    2

static const velvet_theme_palette_t g_themes[3] = {
    {
        .theme_name = "KADIKOY VANILLA 1.0 [KEHRIBAR]",
        .bg_primary = 0xFF14181F,
        .surface_card = 0xFF1E242E,
        .accent_primary = 0xFFE6B86A,
        .text_primary = 0xFFF5F2EB,
        .text_muted = 0xFF9AA4B2,
        .border_subtle = 0xFF2E3746
    },
    {
        .theme_name = "BOGAZICI GECE 1.0 [TURKUAZ]",
        .bg_primary = 0xFF0E1722,
        .surface_card = 0xFF162436,
        .accent_primary = 0xFF4FD1C5,
        .text_primary = 0xFFF0F9FF,
        .text_muted = 0xFF8FB3CC,
        .border_subtle = 0xFF243B55
    },
    {
        .theme_name = "BESIKTAS KARTAL 1.0 [SIYAH-BEYAZ]",
        .bg_primary = 0xFF101012,
        .surface_card = 0xFF1B1B1F,
        .accent_primary = 0xFFE53E3E,
        .text_primary = 0xFFFFFFFF,
        .text_muted = 0xFFA0A0A8,
        .border_subtle = 0xFF32323A
    }
};

static int g_theme_idx = 0;
static int g_wp_mode = 1;
static velvet_theme_palette_t active_palette;

static uint32_t g_card_x = 0;
static uint32_t g_card_y = 0;
static uint32_t g_card_w = 640;
static uint32_t g_card_h = 468;
static int      g_pos_initialized = 0;

static int     g_is_dragging = 0;
static int32_t g_drag_offset_x = 0;
static int32_t g_drag_offset_y = 0;
static int     g_prev_btn = 0;

static int g_win_state = WIN_STATE_OPEN;
static const char* g_last_arch = "X86_64";
static char g_saved_in[42] = "_";
static char g_saved_out[64] = "BIR KOMUT YAZIP ENTER TUSUNA BASIN...";

static void str_copy_safe(char* dst, const char* src, int max_len) {
    int i = 0;
    while (src && src[i] && i < max_len - 1) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = 0;
}

static void ui_print(const char* s) {
    while (*s) arch_serial_putc(*s++);
}

void kadikoy_ui_init(void) {
    active_palette = g_themes[0];
    gfx_init();
    ui_print("[UI] Kadikoy Tasarim Dili (Wallpaper + Live Themes) baslatildi.\n");
}

void kadikoy_ui_apply_palette(const velvet_theme_palette_t* palette) {
    if (!palette) return;
    active_palette = *palette;
}

const char* kadikoy_ui_cycle_theme(void) {
    g_theme_idx = (g_theme_idx + 1) % 3;
    active_palette = g_themes[g_theme_idx];
    kadikoy_ui_render_boot_banner(0);
    return active_palette.theme_name;
}

const char* kadikoy_ui_toggle_wallpaper(void) { g_wp_mode = (g_wp_mode + 1) % 3; kadikoy_ui_render_boot_banner(0); if (g_wp_mode == 1) return "DUVAR KAGIDI: BOGAZICI GECE [TURKUAZ]"; if (g_wp_mode == 2) return "DUVAR KAGIDI: GEOMETRIK UFUK [ALTIN]"; return "DUVAR KAGIDI: KLASIK GRADYAN"; }

int kadikoy_ui_is_window_open(void) {
    return (g_win_state == WIN_STATE_OPEN) ? 1 : 0;
}

static void kadikoy_ui_draw_taskbar(uint32_t w, uint32_t h) {
    uint32_t bar_h = 38;
    uint32_t bar_y = h - bar_h;

    gfx_fill_gradient_v(0, bar_y, w, bar_h, active_palette.surface_card, active_palette.bg_primary);
    fb_fill_rect(0, bar_y, w, 1, active_palette.border_subtle);

    uint32_t btn_w = (g_win_state == WIN_STATE_CLOSED) ? 215 : 245;
    uint32_t btn_bg = (g_win_state == WIN_STATE_OPEN) ? active_palette.bg_primary : active_palette.accent_primary;
    uint32_t btn_fg = (g_win_state == WIN_STATE_OPEN) ? active_palette.accent_primary : active_palette.bg_primary;

    gfx_fill_round_rect(14, bar_y + 6, btn_w, 26, 6, btn_bg);
    gfx_draw_round_rect(14, bar_y + 6, btn_w, 26, 6, active_palette.accent_primary);

    if (g_win_state == WIN_STATE_CLOSED) {
        font_draw_string(26, bar_y + 12, "+ SISTEM MERKEZINI AC", btn_fg, 1);
    }
    else if (g_win_state == WIN_STATE_MINIMIZED) {
        font_draw_string(26, bar_y + 12, "^ SISTEM MERKEZI [SIMGE]", btn_fg, 1);
    }
    else {
        font_draw_string(26, bar_y + 12, "* KADIKOY SISTEM MERKEZI", btn_fg, 1);
    }
}

static void kadikoy_ui_draw_shell_box(void) {
    if (!fb_is_available() || g_win_state != WIN_STATE_OPEN) return;

    uint32_t box_x = g_card_x + 24;
    uint32_t box_y = g_card_y + 298;
    uint32_t box_w = g_card_w - 48;
    uint32_t box_h = 92;

    gfx_fill_round_rect(box_x, box_y, box_w, box_h, 8, active_palette.bg_primary);
    gfx_draw_round_rect(box_x, box_y, box_w, box_h, 8, active_palette.accent_primary);

    font_draw_string(box_x + 14, box_y + 14, "VSH>", active_palette.accent_primary, 1);
    font_draw_string(box_x + 54, box_y + 14, g_saved_in, active_palette.text_primary, 1);

    font_draw_string(box_x + 14, box_y + 42, g_saved_out, active_palette.text_muted, 1);
    font_draw_string(box_x + 14, box_y + 66, "KOMUTLAR: HELP, SYSINFO, VPK, THEME, WALLPAPER, GFX", active_palette.border_subtle, 1);
}

void kadikoy_ui_update_shell(const char* input_line, const char* output_line) {
    str_copy_safe(g_saved_in, input_line, sizeof(g_saved_in));
    str_copy_safe(g_saved_out, output_line, sizeof(g_saved_out));
    kadikoy_ui_draw_shell_box();
    fb_swap_buffers();
}

void kadikoy_ui_render_boot_banner(const char* arch_name) {
    if (arch_name) {
        g_last_arch = arch_name;
    }

    if (!fb_is_available()) return;

    uint32_t w = fb_get_width();
    uint32_t h = fb_get_height();

    if (!g_pos_initialized) {
        g_card_x = (w > g_card_w) ? (w - g_card_w) / 2 : 20;
        g_card_y = (h > g_card_h) ? (h - g_card_h) / 2 : 60;
        g_pos_initialized = 1;
    }

    /* 1. Arka Plan: Bogazici Gece Duvar Kagidi veya Tema Gradyani */
    if (g_wp_mode > 0) { gfx_draw_wallpaper(g_wp_mode); }
    else {
        gfx_fill_gradient_v(0, 0, w, h, active_palette.surface_card, active_palette.bg_primary);
    }

    /* 2. Ust Sistem Cubugu */
    gfx_fill_gradient_v(0, 0, w, 44, active_palette.surface_card, active_palette.bg_primary);
    fb_fill_rect(0, 44, w, 2, active_palette.accent_primary);

    gfx_fill_round_rect(16, 12, 20, 20, 4, active_palette.accent_primary);
    font_draw_string(46, 15, "SORF CORP - VELVET OS 1.0 BETA 3", active_palette.text_primary, 2);

    uint32_t tbtn_x = w - 216;
    uint32_t wbtn_x = tbtn_x - 104;

    /* Sag Ust Duvar Kagidi Butonu */
    gfx_fill_round_rect(wbtn_x, 10, 96, 24, 6, active_palette.bg_primary);
    gfx_draw_round_rect(wbtn_x, 10, 96, 24, 6, active_palette.accent_primary);
    font_draw_string(wbtn_x + 12, 18, "DUVAR KAG.", active_palette.accent_primary, 1);

    /* Sag Ust Canli Tema Degistirici Butonu */
    gfx_fill_round_rect(tbtn_x, 10, 88, 24, 6, active_palette.accent_primary);
    font_draw_string(tbtn_x + 14, 18, "TEMA DEG.", active_palette.bg_primary, 1);

    /* Sag Ust Mimari Rozeti */
    gfx_fill_round_rect(w - 118, 10, 102, 24, 6, active_palette.bg_primary);
    gfx_draw_round_rect(w - 118, 10, 102, 24, 6, active_palette.accent_primary);
    font_draw_string(w - 104, 18, g_last_arch, active_palette.accent_primary, 1);

    /* 3. Alt Gorev Cubugu */
    kadikoy_ui_draw_taskbar(w, h);

    if (g_win_state != WIN_STATE_OPEN) {
        font_draw_string(28, 70, "MASAUSTU HAZIR - PENCEREYI ACMAK ICIN SOL ALT BUTONA TIKLAYIN.", active_palette.text_muted, 1);
        fb_swap_buffers();
        return;
    }

    /* 4. Merkez Kadikoy Penceresi */
    gfx_fill_rect_alpha(g_card_x + 8, g_card_y + 10, g_card_w, g_card_h, 0xFF040608, 130);
    gfx_fill_round_rect(g_card_x, g_card_y, g_card_w, g_card_h, 12, active_palette.surface_card);
    gfx_draw_round_rect(g_card_x, g_card_y, g_card_w, g_card_h, 12,
        g_is_dragging ? active_palette.accent_primary : active_palette.border_subtle);

    /* Pencere Baslik Cubugu */
    gfx_fill_gradient_v(g_card_x + 6, g_card_y + 4, g_card_w - 12, 40,
        active_palette.bg_primary, active_palette.surface_card);
    fb_fill_rect(g_card_x + 2, g_card_y + 44, g_card_w - 4, 2, active_palette.accent_primary);
    font_draw_string(g_card_x + 18, g_card_y + 18, "KADIKOY TASARIM DILI - SISTEM MERKEZI [GFX 1.0]", active_palette.text_primary, 1);

    /* Pencere Butonlari (_) ve (X) */
    uint32_t min_x = g_card_x + g_card_w - 64;
    uint32_t cls_x = g_card_x + g_card_w - 34;
    uint32_t btn_y = g_card_y + 11;

    gfx_fill_round_rect(min_x, btn_y, 24, 22, 5, active_palette.surface_card);
    gfx_draw_round_rect(min_x, btn_y, 24, 22, 5, active_palette.text_muted);
    font_draw_string(min_x + 8, btn_y + 4, "_", active_palette.text_primary, 1);

    gfx_fill_round_rect(cls_x, btn_y, 24, 22, 5, 0xFFB84A39);
    gfx_draw_round_rect(cls_x, btn_y, 24, 22, 5, active_palette.accent_primary);
    font_draw_string(cls_x + 8, btn_y + 4, "X", active_palette.text_primary, 1);

    /* Bilgi Karti 1 - Aktif Tema */
    gfx_fill_round_rect(g_card_x + 24, g_card_y + 66, g_card_w - 48, 62, 8, active_palette.bg_primary);
    gfx_draw_round_rect(g_card_x + 24, g_card_y + 66, g_card_w - 48, 62, 8, active_palette.border_subtle);
    gfx_fill_round_rect(g_card_x + 38, g_card_y + 84, 24, 24, 6, active_palette.accent_primary);
    font_draw_string(g_card_x + 74, g_card_y + 80, "AKTIF TEMA      :", active_palette.text_primary, 1);
    font_draw_string(g_card_x + 218, g_card_y + 80, active_palette.theme_name, active_palette.accent_primary, 1);
    font_draw_string(g_card_x + 74, g_card_y + 100, "GRAFIK MOTORU   : VELVET GFX 1.0 (DOUBLE-BUFFERED)", active_palette.text_muted, 1);

    /* Bilgi Karti 2 - Kabuk */
    gfx_fill_round_rect(g_card_x + 24, g_card_y + 142, g_card_w - 48, 62, 8, active_palette.bg_primary);
    gfx_draw_round_rect(g_card_x + 24, g_card_y + 142, g_card_w - 48, 62, 8, active_palette.border_subtle);
    gfx_fill_round_rect(g_card_x + 38, g_card_y + 160, 24, 24, 6, active_palette.text_primary);
    font_draw_string(g_card_x + 74, g_card_y + 156, "CEKIRDEK KABUGU : VELVET-SHELL V0.1.0 [HAZIR]", active_palette.text_primary, 1);
    font_draw_string(g_card_x + 74, g_card_y + 176, "DEPO SENKRON    : ALP-MAN/ROLLYSBACK (MULTI-ARCH)", active_palette.text_muted, 1);

    /* Bilgi Karti 3 - Firefox 133 */
    gfx_fill_round_rect(g_card_x + 24, g_card_y + 218, g_card_w - 48, 62, 8, active_palette.bg_primary);
    gfx_draw_round_rect(g_card_x + 24, g_card_y + 218, g_card_w - 48, 62, 8, active_palette.border_subtle);
    gfx_fill_round_rect(g_card_x + 38, g_card_y + 236, 24, 24, 6, 0xFFE07A3F);
    font_draw_string(g_card_x + 74, g_card_y + 232, "WEB TARAYICI    : FIREFOX 133.0 [ROLLYSBACK VPK]", active_palette.text_primary, 1);
    font_draw_string(g_card_x + 74, g_card_y + 252, "DURUM           : LADIK BROWSER MOTORUNA HAZIR", active_palette.text_muted, 1);

    /* Alt Durum & Beta 3 Rozeti */
    font_draw_string(g_card_x + 24, g_card_y + g_card_h - 38, "DURUM: CANLI KABUK ETKIN", active_palette.text_muted, 1);

    uint32_t sbtn_w = 180;
    uint32_t sbtn_x = g_card_x + g_card_w - sbtn_w - 24;
    uint32_t sbtn_y = g_card_y + g_card_h - 50;
    gfx_fill_round_rect(sbtn_x, sbtn_y, sbtn_w, 32, 8, active_palette.accent_primary);
    font_draw_string(sbtn_x + 18, sbtn_y + 12, "VELVET 1.0 BETA 3", active_palette.bg_primary, 1);

    kadikoy_ui_draw_shell_box();
    fb_swap_buffers();
}

int kadikoy_ui_handle_click(int32_t mx, int32_t my) {
    if (!fb_is_available()) return 0;

    uint32_t w = fb_get_width();
    uint32_t h = fb_get_height();
    uint32_t bar_y = h - 38;

    int32_t tbtn_x = (int32_t)(w - 216);
    int32_t wbtn_x = tbtn_x - 104;

    /* 1. Sag Ust Duvar Kagidi Butonu */
    if (mx >= wbtn_x && mx <= wbtn_x + 96 && my >= 10 && my <= 34) {
        const char* wp_msg = kadikoy_ui_toggle_wallpaper();
        str_copy_safe(g_saved_out, wp_msg, sizeof(g_saved_out));
        kadikoy_ui_render_boot_banner(0);
        return 1;
    }

    /* 2. Sag Ust Canli Tema Degistirici Butonu */
    if (mx >= tbtn_x && mx <= tbtn_x + 88 && my >= 10 && my <= 34) {
        const char* new_t = kadikoy_ui_cycle_theme();
        str_copy_safe(g_saved_out, new_t, sizeof(g_saved_out));
        kadikoy_ui_render_boot_banner(0);
        return 1;
    }

    /* 3. Alt Gorev Cubugu Butonu */
    if (mx >= 14 && mx <= 259 && my >= (int32_t)(bar_y + 6) && my <= (int32_t)(bar_y + 32)) {
        g_win_state = (g_win_state == WIN_STATE_OPEN) ? WIN_STATE_MINIMIZED : WIN_STATE_OPEN;
        kadikoy_ui_render_boot_banner(0);
        return 1;
    }

    /* 4. Pencere Sag Ust Butonlari */
    if (g_win_state == WIN_STATE_OPEN) {
        int32_t min_x = (int32_t)(g_card_x + g_card_w - 64);
        int32_t cls_x = (int32_t)(g_card_x + g_card_w - 34);
        int32_t btn_y = (int32_t)(g_card_y + 11);

        if (mx >= min_x && mx <= min_x + 24 && my >= btn_y && my <= btn_y + 22) {
            g_win_state = WIN_STATE_MINIMIZED;
            kadikoy_ui_render_boot_banner(0);
            return 1;
        }

        if (mx >= cls_x && mx <= cls_x + 24 && my >= btn_y && my <= btn_y + 22) {
            g_win_state = WIN_STATE_CLOSED;
            g_pos_initialized = 0;
            str_copy_safe(g_saved_in, "_", sizeof(g_saved_in));
            str_copy_safe(g_saved_out, "BIR KOMUT YAZIP ENTER TUSUNA BASIN...", sizeof(g_saved_out));
            kadikoy_ui_render_boot_banner(0);
            return 1;
        }
    }

    return 0;
}

int kadikoy_ui_handle_mouse(int32_t mx, int32_t my, int btn_down) {
    if (!fb_is_available()) return 0;

    int just_pressed = (btn_down && !g_prev_btn);
    int just_released = (!btn_down && g_prev_btn);
    g_prev_btn = btn_down;

    if (just_released && g_is_dragging) {
        g_is_dragging = 0;
        kadikoy_ui_render_boot_banner(0);
        return 1;
    }

    if (just_pressed) {
        if (kadikoy_ui_handle_click(mx, my)) {
            return 1;
        }

        if (g_win_state == WIN_STATE_OPEN) {
            int32_t title_x1 = (int32_t)g_card_x;
            int32_t title_x2 = (int32_t)(g_card_x + g_card_w - 72);
            int32_t title_y1 = (int32_t)g_card_y;
            int32_t title_y2 = (int32_t)(g_card_y + 44);

            if (mx >= title_x1 && mx <= title_x2 && my >= title_y1 && my <= title_y2) {
                g_is_dragging = 1;
                g_drag_offset_x = mx - (int32_t)g_card_x;
                g_drag_offset_y = my - (int32_t)g_card_y;
                kadikoy_ui_render_boot_banner(0);
                return 1;
            }
        }
    }

    if (g_is_dragging && btn_down && g_win_state == WIN_STATE_OPEN) {
        int32_t new_x = mx - g_drag_offset_x;
        int32_t new_y = my - g_drag_offset_y;

        int32_t max_x = (int32_t)fb_get_width() - (int32_t)g_card_w - 8;
        int32_t max_y = (int32_t)fb_get_height() - (int32_t)g_card_h - 42;

        if (new_x < 4) new_x = 4;
        if (new_y < 48) new_y = 48;
        if (max_x > 4 && new_x > max_x) new_x = max_x;
        if (max_y > 48 && new_y > max_y) new_y = max_y;

        int32_t diff_x = new_x - (int32_t)g_card_x;
        int32_t diff_y = new_y - (int32_t)g_card_y;
        if (diff_x < 0) diff_x = -diff_x;
        if (diff_y < 0) diff_y = -diff_y;

        if (diff_x >= 3 || diff_y >= 3) {
            g_card_x = (uint32_t)new_x;
            g_card_y = (uint32_t)new_y;
            kadikoy_ui_render_boot_banner(0);
            return 1;
        }
    }

    return 0;
}
