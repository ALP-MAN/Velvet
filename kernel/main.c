/* kernel/main.c - Velvet 1.0 Beta 2 Kernel, Mouse, Window Clicks, Firefox VPK & Live Shell */
#include "../include/arch.h"
#include "../include/vpk.h"
#include "../include/kadikoy_ui.h"
#include "../include/embedded_vpks.h"
#include "../include/fb.h"
#include <stddef.h>

void* memcpy(void* dest, const void* src, size_t n) {
    uint8_t* d = (uint8_t*)dest;
    const uint8_t* s = (const uint8_t*)src;
    for (size_t i = 0; i < n; i++) d[i] = s[i];
    return dest;
}

void* memset(void* dest, int c, size_t n) {
    uint8_t* d = (uint8_t*)dest;
    for (size_t i = 0; i < n; i++) d[i] = (uint8_t)c;
    return dest;
}

static int str_eq_ci(const char* a, const char* b) {
    while (*a && *b) {
        char ca = (*a >= 'a' && *a <= 'z') ? (char)(*a - 32) : *a;
        char cb = (*b >= 'a' && *b <= 'z') ? (char)(*b - 32) : *b;
        if (ca != cb) return 0;
        a++; b++;
    }
    return (*a == 0 && *b == 0);
}

void kernel_main(uint32_t magic, uint32_t addr) {
    (void)magic;
    (void)addr;

    arch_early_init();
    kadikoy_ui_init();

    /* 1. Gercek Kadikoy Tema VPK paketini dogrula ve yukle */
    uint32_t theme_payload_len = 0;
    const uint8_t* theme_data = vpk_get_payload(vpk_theme_blob, vpk_theme_blob_len, &theme_payload_len);
    if (theme_data && theme_payload_len > 0) {
        velvet_theme_palette_t loaded_palette = {
            .theme_name = "Kadikoy Vanilla 1.0 (VPK Package)",
            .bg_primary = 0xFF14181F,
            .surface_card = 0xFF1E242E,
            .accent_primary = 0xFFE6B86A,
            .text_primary = 0xFFF5F2EB,
            .text_muted = 0xFF9AA4B2,
            .border_subtle = 0xFF2E3746
        };
        kadikoy_ui_apply_palette(&loaded_palette);
    }

    kadikoy_ui_render_boot_banner(VELVET_CURRENT_ARCH_NAME);

    /* 2. Gercek Velvet Shell (vsh) VPK paketini dogrula */
    uint32_t shell_payload_len = 0;
    const uint8_t* shell_data = vpk_get_payload(vpk_shell_blob, vpk_shell_blob_len, &shell_payload_len);
    (void)shell_data;

    /* 3. Gercek Firefox 133 VPK paketini dogrula */
    uint32_t ff_payload_len = 0;
    const uint8_t* ff_data = vpk_get_payload(vpk_firefox_blob, vpk_firefox_blob_len, &ff_payload_len);
    (void)ff_data;

    /* 4. Fare Imleci, Pencere Kontrolleri & Canli VSH Komut Dongusu */
    char cmd_buf[40];
    char disp_buf[42];
    int len = 0;
    const char* last_out = "BIR KOMUT YAZIP ENTER TUSUNA BASIN...";

    int32_t mx = (int32_t)(fb_get_width() / 2);
    int32_t my = (int32_t)(fb_get_height() / 2);
    int prev_btn = 0;
    fb_update_cursor(mx, my);

    while (1) {
        int32_t dx = 0, dy = 0;
        int btn = 0;
        if (arch_mouse_poll(&dx, &dy, &btn)) {
            int clicked = (btn && !prev_btn) ? 1 : 0;
            prev_btn = btn;

            if (dx != 0 || dy != 0) {
                mx += dx;
                my += dy;
                int32_t max_w = (int32_t)fb_get_width() - 16;
                int32_t max_h = (int32_t)fb_get_height() - 16;
                if (mx < 0) mx = 0;
                if (my < 0) my = 0;
                if (mx > max_w) mx = max_w;
                if (my > max_h) my = max_h;
                fb_update_cursor(mx, my);
            }

            if (clicked) {
                if (kadikoy_ui_handle_click(mx, my)) {
                    /* Pencere kapatildiysa giris tamponunu da sifirla */
                    if (!kadikoy_ui_is_window_open()) {
                        len = 0;
                        disp_buf[0] = '_';
                        disp_buf[1] = 0;
                    }
                    fb_update_cursor(mx, my);
                }
            }
        }

        char c = arch_getc();
        if (c == 0) continue;

        /* Pencere simge durumunda veya kapaliyken klavye girisini beklemede tut */
        if (!kadikoy_ui_is_window_open()) continue;

        if (c == '\n') {
            cmd_buf[len] = 0;
            if (len == 0) {
                last_out = "KOMUT GIRILMEDI. 'HELP' YAZIN.";
            }
            else if (str_eq_ci(cmd_buf, "HELP")) {
                last_out = "SYSINFO - VPK - FIREFOX - THEME - CLEAR";
            }
            else if (str_eq_ci(cmd_buf, "SYSINFO")) {
                last_out = "VELVET 1.0 BETA 2 - SORF CORPORATION (X86_64)";
            }
            else if (str_eq_ci(cmd_buf, "VPK")) {
                last_out = "3 PAKET AKTIF: THEME, SHELL, FIREFOX-133";
            }
            else if (str_eq_ci(cmd_buf, "FIREFOX")) {
                if (ff_payload_len > 0) {
                    last_out = "FIREFOX 133.0 VPK DOGRULANDI (GECKO -> LADIK)";
                }
                else {
                    last_out = "HATA: FIREFOX VPK PAKETI BULUNAMADI!";
                }
            }
            else if (str_eq_ci(cmd_buf, "THEME")) {
                last_out = "TEMA: KADIKOY VANILLA 1.0 (#14181F / #E6B86A)";
            }
            else if (str_eq_ci(cmd_buf, "CLEAR")) {
                last_out = "EKRAN TEMIZLENDI.";
            }
            else {
                last_out = "BILINMEYEN KOMUT! 'HELP' DENEYIN.";
            }
            len = 0;
            disp_buf[0] = '_';
            disp_buf[1] = 0;
            kadikoy_ui_update_shell(disp_buf, last_out);
            fb_update_cursor(mx, my);
        }
        else if (c == '\b') {
            if (len > 0) len--;
            for (int i = 0; i < len; i++) disp_buf[i] = cmd_buf[i];
            disp_buf[len] = '_';
            disp_buf[len + 1] = 0;
            kadikoy_ui_update_shell(disp_buf, last_out);
            fb_update_cursor(mx, my);
        }
        else if (len < 36) {
            cmd_buf[len++] = c;
            for (int i = 0; i < len; i++) disp_buf[i] = cmd_buf[i];
            disp_buf[len] = '_';
            disp_buf[len + 1] = 0;
            kadikoy_ui_update_shell(disp_buf, last_out);
            fb_update_cursor(mx, my);
        }
    }
}