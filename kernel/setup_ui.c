/* kernel/setup_ui.c - Velvet 1.0 Beta 4 Kadikoy OOBE Setup Wizard */
#include "../include/setup_ui.h"
#include "../include/kadikoy_ui.h"
#include "../include/fb.h"
#include "../include/font.h"
#include "../include/gfx.h"

static int g_setup_active = 1;
static int g_step         = 0; /* 0: Dil, 1: Kimlik, 2: Tema, 3: VPK Kurulum */
static int g_lang_idx     = 0; /* 0: TR, 1: IT, 2: EN */
static int g_prev_btn     = 0;

static const char *g_langs[3] = {
    "TURKCE (TURKIYE)  - VARSAYILAN",
    "ITALIANO (ITALIA) - DUOLINGO 1141",
    "ENGLISH (GLOBAL)"
};

void setup_ui_init(void) {
    g_setup_active = 1;
    g_step = 0;
}

void setup_ui_open(void) {
    g_setup_active = 1;
    g_step = 0;
    setup_ui_render();
}

int setup_ui_is_active(void) {
    return g_setup_active;
}

void setup_ui_next_step(void) {
    if (!g_setup_active) return;
    if (g_step < 3) {
        g_step++;
        setup_ui_render();
    } else {
        g_setup_active = 0;
        kadikoy_ui_render_boot_banner(0);
    }
}

void setup_ui_render(void) {
    if (!fb_is_available() || !g_setup_active) return;

    uint32_t w = fb_get_width();
    uint32_t h = fb_get_height();

    gfx_draw_wallpaper(2);
    gfx_fill_rect_alpha(0, 0, w, h, 0xFF0A0D12, 165);

    uint32_t cw = 640, ch = 400;
    uint32_t cx = (w - cw) / 2;
    uint32_t cy = (h - ch) / 2;

    gfx_fill_rect_alpha(cx + 8, cy + 10, cw, ch, 0xFF000000, 140);
    gfx_fill_round_rect(cx, cy, cw, ch, 14, 0xFF1E242E);
    gfx_draw_round_rect(cx, cy, cw, ch, 14, 0xFFE6B86A);

    gfx_fill_gradient_v(cx + 4, cy + 4, cw - 8, 48, 0xFF14181F, 0xFF1E242E);
    fb_fill_rect(cx + 2, cy + 52, cw - 4, 2, 0xFFE6B86A);
    font_draw_string(cx + 24, cy + 18, "VELVET OS 1.0 - ILK KURULUM SIHIRBAZI", 0xFFF5F2EB, 2);

    /* Adim Gostergesi */
    for (int i = 0; i < 4; i++) {
        uint32_t sx = cx + 24 + (uint32_t)(i * 150);
        uint32_t sy = cy + 68;
        uint32_t col = (i <= g_step) ? 0xFFE6B86A : 0xFF2E3746;
        gfx_fill_round_rect(sx, sy, 138, 6, 3, col);
    }

    if (g_step == 0) {
        font_draw_string(cx + 28, cy + 98,  "ADIM 1/4 : HOS GELDINIZ & DIL SECIMI", 0xFFE6B86A, 1);
        font_draw_string(cx + 28, cy + 124, "KADIKOY TASARIM DILI ILE KURULUMA BASLAYIN:", 0xFF9AA4B2, 1);
        for (int i = 0; i < 3; i++) {
            uint32_t ly = cy + 158 + (uint32_t)(i * 44);
            uint32_t bg = (i == g_lang_idx) ? 0xFFE6B86A : 0xFF14181F;
            uint32_t fg = (i == g_lang_idx) ? 0xFF14181F : 0xFFF5F2EB;
            gfx_fill_round_rect(cx + 28, ly, cw - 56, 34, 8, bg);
            gfx_draw_round_rect(cx + 28, ly, cw - 56, 34, 8, 0xFF2E3746);
            font_draw_string(cx + 46, ly + 12, g_langs[i], fg, 1);
        }
    } else if (g_step == 1) {
        font_draw_string(cx + 28, cy + 98,  "ADIM 2/4 : KULLANICI & DIEGO SUNUCU KIMLIGI", 0xFFE6B86A, 1);
        gfx_fill_round_rect(cx + 28, cy + 138, cw - 56, 130, 8, 0xFF14181F);
        gfx_draw_round_rect(cx + 28, cy + 138, cw - 56, 130, 8, 0xFF2E3746);
        font_draw_string(cx + 46, cy + 158, "KULLANICI ADI    : MAESTRO (ONDER ALP)", 0xFFF5F2EB, 1);
        font_draw_string(cx + 46, cy + 184, "CIHAZ / HEDEF    : HP 15-bs0xx (i3-6006U) / VM", 0xFFF5F2EB, 1);
        font_draw_string(cx + 46, cy + 210, "DIEGO 1.3 NODE   : HP PAVILION 570 (COM1)", 0xFFE6B86A, 1);
        font_draw_string(cx + 46, cy + 236, "PAKET REPOSU     : ROLLYSBACK (.VPK EKOSISTEMI)", 0xFF9AA4B2, 1);
    } else if (g_step == 2) {
        font_draw_string(cx + 28, cy + 98,  "ADIM 3/4 : GORUNUM & TEMA TERCIHI", 0xFFE6B86A, 1);
        gfx_fill_round_rect(cx + 28, cy + 138, cw - 56, 110, 8, 0xFF14181F);
        gfx_draw_round_rect(cx + 28, cy + 138, cw - 56, 110, 8, 0xFFE6B86A);
        font_draw_string(cx + 46, cy + 162, "AKTIF TEMA       : KADIKOY VANILLA 1.0 [KEHRIBAR]", 0xFFF5F2EB, 1);
        font_draw_string(cx + 46, cy + 188, "DUVAR KAGIDI     : SORF GEOMETRIK UFUK [ALTIN]", 0xFF9AA4B2, 1);
        font_draw_string(cx + 46, cy + 214, "NOT: MASAUSTUNDE [TEMA DEG.] ILE DEGISIR.", 0xFFE6B86A, 1);
    } else {
        font_draw_string(cx + 28, cy + 98,  "ADIM 4/4 : VPK PAKETLERI HAZIRLANIYOR...", 0xFFE6B86A, 1);
        gfx_fill_round_rect(cx + 28, cy + 138, cw - 56, 108, 8, 0xFF14181F);
        gfx_draw_round_rect(cx + 28, cy + 138, cw - 56, 108, 8, 0xFF2E3746);
        font_draw_string(cx + 46, cy + 156, "[OK] velvet-kadikoy-theme v0.1.0", 0xFF4FD1C5, 1);
        font_draw_string(cx + 46, cy + 178, "[OK] velvet-shell v0.1.0 + velvet-firefox v133.0", 0xFF4FD1C5, 1);
        font_draw_string(cx + 46, cy + 200, "[OK] diego-1.3-node + hp-15-bs0xx-drivers.vpk", 0xFF4FD1C5, 1);

        gfx_fill_round_rect(cx + 28, cy + 266, cw - 56, 18, 6, 0xFF14181F);
        gfx_fill_round_rect(cx + 30, cy + 268, cw - 60, 14, 5, 0xFFE6B86A);
        font_draw_string(cx + 28, cy + 292, "DURUM: %100 TAMAMLANDI - MASAUSTUNE GECMEYE HAZIR", 0xFFF5F2EB, 1);
    }

    /* Alt Ileri / Bitir Butonu */
    uint32_t bx = cx + cw - 176;
    uint32_t by = cy + ch - 56;
    gfx_fill_round_rect(bx, by, 148, 36, 8, 0xFFE6B86A);
    font_draw_string(bx + 26, by + 13, (g_step < 3) ? "ILERI ->" : "BASLA [OK]", 0xFF14181F, 1);

    fb_swap_buffers();
}

int setup_ui_handle_mouse(int32_t mx, int32_t my, int btn_down) {
    if (!g_setup_active || !fb_is_available()) return 0;
    int just_pressed = (btn_down && !g_prev_btn);
    g_prev_btn = btn_down;
    if (!just_pressed) return 0;

    uint32_t w = fb_get_width();
    uint32_t h = fb_get_height();
    uint32_t cw = 640, ch = 400;
    uint32_t cx = (w - cw) / 2;
    uint32_t cy = (h - ch) / 2;

    if (g_step == 0) {
        for (int i = 0; i < 3; i++) {
            int32_t ly = (int32_t)(cy + 158 + (uint32_t)(i * 44));
            if (mx >= (int32_t)(cx + 28) && mx <= (int32_t)(cx + cw - 28) && my >= ly && my <= ly + 34) {
                g_lang_idx = i;
                setup_ui_render();
                return 1;
            }
        }
    }

    int32_t bx = (int32_t)(cx + cw - 176);
    int32_t by = (int32_t)(cy + ch - 56);
    if (mx >= bx && mx <= bx + 148 && my >= by && my <= by + 36) {
        setup_ui_next_step();
        return 1;
    }
    return 1;
}
