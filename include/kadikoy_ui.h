/* include/kadikoy_ui.h - Kadikoy Tasarim Dili & Vanilla UI */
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
void kadikoy_ui_render_boot_banner(const char* arch_name);
void kadikoy_ui_update_shell(const char* input_line, const char* output_line);

#endif