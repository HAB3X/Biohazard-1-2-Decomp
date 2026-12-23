/* BOTH GAMES | include > print_text_decls.h */
#ifndef PRINT_TEXT_DECLS_H
#define PRINT_TEXT_DECLS_H

#include "common.h"

void set_second_font_clut(s32 clut);
void set_second_font_color(u32 color);
void draw_formatted_default_font_text(char*, ...);

#endif
