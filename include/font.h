/* include/font.h - Velvet 1.0 8x8 Bitmap Font Engine */
#ifndef VELVET_FONT_H
#define VELVET_FONT_H

#include <stdint.h>

void font_draw_char(uint32_t x, uint32_t y, char c, uint32_t color, uint32_t scale);
void font_draw_string(uint32_t x, uint32_t y, const char* str, uint32_t color, uint32_t scale);

#endif