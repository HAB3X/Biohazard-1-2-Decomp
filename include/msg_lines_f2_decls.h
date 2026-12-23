/* BOTH GAMES | include > msg_lines_f2_decls.h */
#ifndef MSG_LINES_F2_DECLS_H
#define MSG_LINES_F2_DECLS_H

#include "common.h"

char *strstr(const char *, const char *);
s32 draw_tagged_text_line(s32, s32, char *, s32);
void Font_DoNothing(void);
void func_001B5F20(void);
void set_font_glyph_sizes(u32 size, u32 height);
void set_second_font_clut(s32);
void set_second_font_color(u32);
extern char D_005F1ED0[], D_005F1ED8[], D_005F1EE0[], D_005F1EE8[]; /* "%s", "<C3>", "1", "<C7>" (two colour tags) */

#endif
