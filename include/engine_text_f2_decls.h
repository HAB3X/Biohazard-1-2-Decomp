/* FILE 2 ONLY | include > engine_text_f2_decls.h */
#ifndef ENGINE_TEXT_F2_DECLS_H
#define ENGINE_TEXT_F2_DECLS_H

#include "common.h"

void draw_text_no_shadow(char *s);
char *copy_angle_tag_contents(char *s, char *tag);
char *copy_font_char_run(char *s, char *out);
void apply_color_tag_palette(u8 *tag);

#endif
