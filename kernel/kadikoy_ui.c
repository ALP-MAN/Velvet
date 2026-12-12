/* kernel/kadikoy_ui.c - Kadikoy Tasarim Dili & Etkilesimli VSH Paneli */
#include "../include/arch.h"
#include "../include/kadikoy_ui.h"
#include "../include/fb.h"
#include "../include/font.h"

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
static uint32_t g_card_h = 390;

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

void kadikoy_ui_update_shell(const char* input_line, const char* output_line) {
    if (!fb_is_available()) return;

    uint32_t box_x = g_card_x + 24;
    uint32_t box_y = g_card_y + 222;
    uint32_t box_w = g_card_w - 48;
    uint32_t box_h = 92;

    fb_fill_rect(box_x, box_y, box_w, box_h, active_palette.bg_primary);
    fb_draw_border(box_x, box_y, box_w, box_h, 1, active_palette.accent_primary);

    /* Komut giris satiri */
    font_draw_string(box_x + 14, box_y + 14, "VSH>", active_palette.accent_primary, 1);
    font_draw_string(box_x + 54, box_y + 14, input_line, active_palette.text_primary, 1);

    /* Komut cikti satiri */
    font_draw_string(box_x + 14, box_y + 42, output_line, active_palette.text_muted, 1);
    font_draw_string(box_x + 14, box_y + 66, "KOMUTLAR: HELP, SYSINFO, VPK, THEME, REBOOT", active_palette.border_subtle, 1);
}

void kadikoy_ui_render_boot_banner(const char* arch_name) {
    ui_print("+------------------------------------------+\n");
    ui_print("|  VELVET OS 1.0 BETA 1 -  ");
    ui_print(active_palette.theme_name);
    ui_print("\n|  Mimari Katmani       : ");
    ui_print(arch_name);
    ui_print("\n+------------------------------------------+\n");

    if (fb_is_available()) {
        uint32_t w = fb_get_width();
        uint32_t h = fb_get_height();

        fb_fill_rect(0, 0, w, h, active_palette.bg_primary);

        /* Ust Sistem Cubugu */
        fb_fill_rect(0, 0, w, 44, active_palette.surface_card);
        fb_fill_rect(0, 44, w, 2, active_palette.accent_primary);

        fb_fill_rect(16, 12, 20, 20, active_palette.accent_primary);
        font_draw_string(46, 15, "SORF CORP - VELVET OS 1.0 BETA 1", active_palette.text_primary, 2);

        fb_fill_rect(w - 118, 10, 102, 24, active_palette.bg_primary);
        fb_draw_border(w - 118, 10, 102, 24, 1, active_palette.accent_primary);
        font_draw_string(w - 104, 18, arch_name, active_palette.accent_primary, 1);

        /* Merkez Kadikoy Penceresi */
        g_card_x = (w > g_card_w) ? (w - g_card_w) / 2 : 20;
        g_card_y = (h > g_card_h) ? (h - g_card_h) / 2 : 60;

        fb_fill_rect(g_card_x, g_card_y, g_card_w, g_card_h, active_palette.surface_card);
        fb_draw_border(g_card_x, g_card_y, g_card_w, g_card_h, 2, active_palette.border_subtle);

        fb_fill_rect(g_card_x + 2, g_card_y + 2, g_card_w - 4, 42, active_palette.bg_primary);
        fb_fill_rect(g_card_x + 2, g_card_y + 44, g_card_w - 4, 2, active_palette.accent_primary);
        font_draw_string(g_card_x + 18, g_card_y + 18, "KADIKOY TASARIM DILI - SISTEM MERKEZI", active_palette.text_primary, 1);

        fb_fill_rect(g_card_x + g_card_w - 28, g_card_y + 16, 12, 12, active_palette.accent_primary);
        fb_fill_rect(g_card_x + g_card_w - 48, g_card_y + 16, 12, 12, active_palette.text_muted);
        fb_fill_rect(g_card_x + g_card_w - 68, g_card_y + 16, 12, 12, active_palette.border_subtle);

        /* Bilgi Karti 1 */
        fb_fill_rect(g_card_x + 24, g_card_y + 66, g_card_w - 48, 62, active_palette.bg_primary);
        fb_draw_border(g_card_x + 24, g_card_y + 66, g_card_w - 48, 62, 1, active_palette.border_subtle);
        fb_fill_rect(g_card_x + 38, g_card_y + 84, 24, 24, active_palette.accent_primary);
        font_draw_string(g_card_x + 74, g_card_y + 80, "AKTIF TEMA : KADIKOY VANILLA 1.0", active_palette.text_primary, 1);
        font_draw_string(g_card_x + 74, g_card_y + 100, "VPK PAKETI : VELVET-KADIKOY-THEME V0.1.0 [OK]", active_palette.text_muted, 1);

        /* Bilgi Karti 2 */
        fb_fill_rect(g_card_x + 24, g_card_y + 142, g_card_w - 48, 62, active_palette.bg_primary);
        fb_draw_border(g_card_x + 24, g_card_y + 142, g_card_w - 48, 62, 1, active_palette.border_subtle);
        fb_fill_rect(g_card_x + 38, g_card_y + 160, 24, 24, active_palette.text_primary);
        font_draw_string(g_card_x + 74, g_card_y + 156, "CEKIRDEK KABUGU : VELVET-SHELL V0.1.0 [HAZIR]", active_palette.text_primary, 1);
        font_draw_string(g_card_x + 74, g_card_y + 176, "DEPO SENKRON    : ALP-MAN/ROLLYSBACK (MULTI-ARCH)", active_palette.text_muted, 1);

        /* Alt Durum & Buton */
        font_draw_string(g_card_x + 24, g_card_y + g_card_h - 38, "DURUM: CANLI KABUK ETKIN", active_palette.text_muted, 1);

        uint32_t btn_w = 180;
        uint32_t btn_x = g_card_x + g_card_w - btn_w - 24;
        uint32_t btn_y = g_card_y + g_card_h - 50;
        fb_fill_rect(btn_x, btn_y, btn_w, 32, active_palette.accent_primary);
        font_draw_string(btn_x + 18, btn_y + 12, "VELVET 1.0 BETA 1", active_palette.bg_primary, 1);

        kadikoy_ui_update_shell("_", "BIR KOMUT YAZIP ENTER TUSUNA BASIN...");
    }
}