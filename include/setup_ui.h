/* include/setup_ui.h - Velvet 1.0 Beta 4 First-Run Setup Wizard (OOBE) */
#ifndef VELVET_SETUP_UI_H
#define VELVET_SETUP_UI_H

#include <stdint.h>

void setup_ui_init(void);
void setup_ui_open(void);
int  setup_ui_is_active(void);
void setup_ui_render(void);
int  setup_ui_handle_mouse(int32_t mx, int32_t my, int btn_down);
void setup_ui_next_step(void);

#endif
