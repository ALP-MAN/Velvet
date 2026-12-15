/* include/kadikoy_ui.h - Kadikoy Tasarim Dili & Window Manager API */
#ifndef VELVET_KADIKOY_UI_H
#define VELVET_KADIKOY_UI_H

#include <stdint.h>

typedef struct {
    const char* theme_name;
    uint32_t bg_primary;
    uint32_t surface_card;
    uint32_t accent_primary;
    uint32_t text_primary;
    uint32_t text_muted;
    uint32_t border_subtle;
} velvet_theme_palette_t;

void kadikoy_ui_init(void);
void kadikoy_ui_apply_palette(const velvet_theme_palette_t* palette);
const char* kadikoy_ui_toggle_wallpaper(void);
const char* kadikoy_ui_cycle_theme(void);
void kadikoy_ui_render_boot_banner(const char* arch_name);
void kadikoy_ui_update_shell(const char* input_line, const char* output_line);
int  kadikoy_ui_handle_click(int32_t mx, int32_t my);
int  kadikoy_ui_handle_mouse(int32_t mx, int32_t my, int btn_down);
int  kadikoy_ui_is_window_open(void);

#endif