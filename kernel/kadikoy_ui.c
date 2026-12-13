/* kernel/kadikoy_ui.c - Kadikoy Tasarim Dili & Interactive Window Manager */
#include "../include/arch.h"
#include "../include/kadikoy_ui.h"
#include "../include/fb.h"
#include "../include/font.h"

/* Pencere Durumlari: 0 = Acik, 1 = Simge Durumunda, 2 = Kapali */
#define WIN_STATE_OPEN      0
#define WIN_STATE_MINIMIZED 1
#define WIN_STATE_CLOSED    2

static velvet_theme_palette_t active_palette = {
    .theme_name = "Kadikoy Vanilla 1.0 (Built-in)",
    .bg_primary = 0xFF14181F,
    .surface_card = 0xFF1E242E,
    .accent_primary = 0xFFE6B86A,
    .text_primary = 0xFFF5F2EB,
    .text_muted = 0xFF9AA4B2,
    .border_subtle = 0xFF2E3746
};

static uint32_t g_card_x = 0;
static uint32_t g_card_y = 0;
static uint32_t g_card_w = 640;
static uint32_t g_card_h = 468;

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
    ui_print("[UI] Kadikoy Tasarim Dili motoru baslatildi.\n");
}

void kadikoy_ui_apply_palette(const velvet_theme_palette_t* palette) {
    if (!palette) return;
    active_palette = *palette;
    ui_print("[UI] Aktif Tema Guncellendi -> ");
    ui_print(active_palette.theme_name);
    ui_print("\n");
}

int kadikoy_ui_is_window_open(void) {
    return (g_win_state == WIN_STATE_OPEN) ? 1 : 0;
}

static void kadikoy_ui_draw_taskbar(uint32_t w, uint32_t h) {
    uint32_t bar_h = 36;
    uint32_t bar_y = h - bar_h;

    fb_fill_rect(0, bar_y, w, bar_h, active_palette.surface_card);
    fb_fill_rect(0, bar_y, w, 2, active_palette.border_subtle);

    /* Sol Baslat / Sistem Merkezi Geri Yukleme Butonu */
    uint32_t btn_w = (g_win_state == WIN_STATE_CLOSED) ? 210 : 240;
    uint32_t btn_bg = (g_win_state == WIN_STATE_OPEN) ? active_palette.bg_primary : active_palette.accent_primary;
    uint32_t btn_fg = (g_win_state == WIN_STATE_OPEN) ? active_palette.accent_primary : active_palette.bg_primary;

    fb_fill_rect(14, bar_y + 6, btn_w, 24, btn_bg);
    fb_draw_border(14, bar_y + 6, btn_w, 24, 1, active_palette.accent_primary);

    if (g_win_state == WIN_STATE_CLOSED) {
        font_draw_string(26, bar_y + 11, "+ SISTEM MERKEZINI AC", btn_fg, 1);
    }
    else if (g_win_state == WIN_STATE_MINIMIZED) {
        font_draw_string(26, bar_y + 11, "^ SISTEM MERKEZI [SIMGE]", btn_fg, 1);
    }
    else {
        font_draw_string(26, bar_y + 11, "* KADIKOY SISTEM MERKEZI", btn_fg, 1);
    }
}

void kadikoy_ui_update_shell(const char* input_line, const char* output_line) {
    str_copy_safe(g_saved_in, input_line, sizeof(g_saved_in));
    str_copy_safe(g_saved_out, output_line, sizeof(g_saved_out));

    if (!fb_is_available() || g_win_state != WIN_STATE_OPEN) return;

    uint32_t box_x = g_card_x + 24;
    uint32_t box_y = g_card_y + 298;
    uint32_t box_w = g_card_w - 48;
    uint32_t box_h = 92;

    fb_fill_rect(box_x, box_y, box_w, box_h, active_palette.bg_primary);
    fb_draw_border(box_x, box_y, box_w, box_h, 1, active_palette.accent_primary);

    font_draw_string(box_x + 14, box_y + 14, "VSH>", active_palette.accent_primary, 1);
    font_draw_string(box_x + 54, box_y + 14, g_saved_in, active_palette.text_primary, 1);

    font_draw_string(box_x + 14, box_y + 42, g_saved_out, active_palette.text_muted, 1);
    font_draw_string(box_x + 14, box_y + 66, "KOMUTLAR: HELP, SYSINFO, VPK, FIREFOX, CLEAR", active_palette.border_subtle, 1);
}

void kadikoy_ui_render_boot_banner(const char* arch_name) {
    if (arch_name) g_last_arch = arch_name;

    ui_print("+------------------------------------------+\n");
    ui_print("|  VELVET OS 1.0 BETA 2 -  ");
    ui_print(active_palette.theme_name);
    ui_print("\n|  Mimari Katmani       : ");
    ui_print(g_last_arch);
    ui_print("\n+------------------------------------------+\n");

    if (!fb_is_available()) return;

    uint32_t w = fb_get_width();
    uint32_t h = fb_get_height();

    fb_fill_rect(0, 0, w, h, active_palette.bg_primary);

    /* Ust Sistem Cubugu */
    fb_fill_rect(0, 0, w, 44, active_palette.surface_card);
    fb_fill_rect(0, 44, w, 2, active_palette.accent_primary);

    fb_fill_rect(16, 12, 20, 20, active_palette.accent_primary);
    font_draw_string(46, 15, "SORF CORP - VELVET OS 1.0 BETA 2", active_palette.text_primary, 2);

    fb_fill_rect(w - 118, 10, 102, 24, active_palette.bg_primary);
    fb_draw_border(w - 118, 10, 102, 24, 1, active_palette.accent_primary);
    font_draw_string(w - 104, 18, g_last_arch, active_palette.accent_primary, 1);

    /* Alt Gorev Cubugu */
    kadikoy_ui_draw_taskbar(w, h);

    if (g_win_state != WIN_STATE_OPEN) {
        font_draw_string(28, 70, "MASAUSTU HAZIR - PENCEREYI ACMAK ICIN SOL ALT BUTONA TIKLAYIN.", active_palette.text_muted, 1);
        return;
    }

    /* Merkez Kadikoy Penceresi */
    g_card_x = (w > g_card_w) ? (w - g_card_w) / 2 : 20;
    g_card_y = (h > g_card_h) ? (h - g_card_h) / 2 : 60;

    fb_fill_rect(g_card_x, g_card_y, g_card_w, g_card_h, active_palette.surface_card);
    fb_draw_border(g_card_x, g_card_y, g_card_w, g_card_h, 2, active_palette.border_subtle);

    fb_fill_rect(g_card_x + 2, g_card_y + 2, g_card_w - 4, 42, active_palette.bg_primary);
    fb_fill_rect(g_card_x + 2, g_card_y + 44, g_card_w - 4, 2, active_palette.accent_primary);
    font_draw_string(g_card_x + 18, g_card_y + 18, "KADIKOY TASARIM DILI - SISTEM MERKEZI", active_palette.text_primary, 1);

    /* Etkilesimli Pencere Butonlari: Simge Durumuna Kucult (_) ve Kapat (X) */
    uint32_t min_x = g_card_x + g_card_w - 64;
    uint32_t cls_x = g_card_x + g_card_w - 34;
    uint32_t btn_y = g_card_y + 11;

    /* Simge Durumu Butonu (_) */
    fb_fill_rect(min_x, btn_y, 24, 22, active_palette.surface_card);
    fb_draw_border(min_x, btn_y, 24, 22, 1, active_palette.text_muted);
    font_draw_string(min_x + 8, btn_y + 4, "_", active_palette.text_primary, 1);

    /* Kapatma Butonu (X) */
    fb_fill_rect(cls_x, btn_y, 24, 22, 0xFFB84A39);
    fb_draw_border(cls_x, btn_y, 24, 22, 1, active_palette.accent_primary);
    font_draw_string(cls_x + 8, btn_y + 4, "X", active_palette.text_primary, 1);

    /* Bilgi Karti 1 - Tema */
    fb_fill_rect(g_card_x + 24, g_card_y + 66, g_card_w - 48, 62, active_palette.bg_primary);
    fb_draw_border(g_card_x + 24, g_card_y + 66, g_card_w - 48, 62, 1, active_palette.border_subtle);
    fb_fill_rect(g_card_x + 38, g_card_y + 84, 24, 24, active_palette.accent_primary);
    font_draw_string(g_card_x + 74, g_card_y + 80, "AKTIF TEMA      : KADIKOY VANILLA 1.0", active_palette.text_primary, 1);
    font_draw_string(g_card_x + 74, g_card_y + 100, "VPK PAKETI      : VELVET-KADIKOY-THEME V0.1.0 [OK]", active_palette.text_muted, 1);

    /* Bilgi Karti 2 - Kabuk */
    fb_fill_rect(g_card_x + 24, g_card_y + 142, g_card_w - 48, 62, active_palette.bg_primary);
    fb_draw_border(g_card_x + 24, g_card_y + 142, g_card_w - 48, 62, 1, active_palette.border_subtle);
    fb_fill_rect(g_card_x + 38, g_card_y + 160, 24, 24, active_palette.text_primary);
    font_draw_string(g_card_x + 74, g_card_y + 156, "CEKIRDEK KABUGU : VELVET-SHELL V0.1.0 [HAZIR]", active_palette.text_primary, 1);
    font_draw_string(g_card_x + 74, g_card_y + 176, "DEPO SENKRON    : ALP-MAN/ROLLYSBACK (MULTI-ARCH)", active_palette.text_muted, 1);

    /* Bilgi Karti 3 - Firefox 133 */
    fb_fill_rect(g_card_x + 24, g_card_y + 218, g_card_w - 48, 62, active_palette.bg_primary);
    fb_draw_border(g_card_x + 24, g_card_y + 218, g_card_w - 48, 62, 1, active_palette.border_subtle);
    fb_fill_rect(g_card_x + 38, g_card_y + 236, 24, 24, 0xFFE07A3F);
    font_draw_string(g_card_x + 74, g_card_y + 232, "WEB TARAYICI    : FIREFOX 133.0 [ROLLYSBACK VPK]", active_palette.text_primary, 1);
    font_draw_string(g_card_x + 74, g_card_y + 252, "DURUM           : LADIK BROWSER MOTORUNA HAZIR", active_palette.text_muted, 1);

    /* Alt Durum & Buton */
    font_draw_string(g_card_x + 24, g_card_y + g_card_h - 38, "DURUM: CANLI KABUK ETKIN", active_palette.text_muted, 1);

    uint32_t sbtn_w = 180;
    uint32_t sbtn_x = g_card_x + g_card_w - sbtn_w - 24;
    uint32_t sbtn_y = g_card_y + g_card_h - 50;
    fb_fill_rect(sbtn_x, sbtn_y, sbtn_w, 32, active_palette.accent_primary);
    font_draw_string(sbtn_x + 18, sbtn_y + 12, "VELVET 1.0 BETA 2", active_palette.bg_primary, 1);

    kadikoy_ui_update_shell(g_saved_in, g_saved_out);
}

int kadikoy_ui_handle_click(int32_t mx, int32_t my) {
    if (!fb_is_available()) return 0;

    uint32_t w = fb_get_width();
    uint32_t h = fb_get_height();
    uint32_t bar_y = h - 36;

    /* 1. Alt Gorev Cubugu Buton Tiklamasi (Ac / Geri Yukle / Simge Durumu) */
    if (mx >= 14 && mx <= 254 && my >= (int32_t)(bar_y + 6) && my <= (int32_t)(bar_y + 30)) {
        if (g_win_state == WIN_STATE_OPEN) {
            g_win_state = WIN_STATE_MINIMIZED;
        }
        else {
            g_win_state = WIN_STATE_OPEN;
        }
        kadikoy_ui_render_boot_banner(0);
        return 1;
    }

    /* 2. Pencere Acikken Sag Ust Butonlar */
    if (g_win_state == WIN_STATE_OPEN) {
        int32_t min_x = (int32_t)(g_card_x + g_card_w - 64);
        int32_t cls_x = (int32_t)(g_card_x + g_card_w - 34);
        int32_t btn_y = (int32_t)(g_card_y + 11);

        /* Simge Durumuna Kucult (_) */
        if (mx >= min_x && mx <= min_x + 24 && my >= btn_y && my <= btn_y + 22) {
            g_win_state = WIN_STATE_MINIMIZED;
            kadikoy_ui_render_boot_banner(0);
            return 1;
        }

        /* Pencereyi Kapat (X) */
        if (mx >= cls_x && mx <= cls_x + 24 && my >= btn_y && my <= btn_y + 22) {
            g_win_state = WIN_STATE_CLOSED;
            str_copy_safe(g_saved_in, "_", sizeof(g_saved_in));
            str_copy_safe(g_saved_out, "BIR KOMUT YAZIP ENTER TUSUNA BASIN...", sizeof(g_saved_out));
            kadikoy_ui_render_boot_banner(0);
            return 1;
        }
    }

    return 0;
}