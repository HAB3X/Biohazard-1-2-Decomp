/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > print_text.c */
/* NETWK.BIN: printing text with the second font entry, for the network settings screens.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/sys/adxs03.c. */
#include "common.h"
#include "print_text_decls.h"

void set_active_font_cursor_xy_second_entry(s16 x, s16 y);

/* Draws s at x, y.
   File 1 JP/US + File 2 only. */
void yn_printf(s32 x, s32 y, char *s) {
    set_active_font_cursor_xy_second_entry(x, y);
    draw_formatted_default_font_text(s);
}

/* Sets the colour of the text printed after it (the second font entry, palette 0).
   File 1 JP/US + File 2 only. */
void yn_set_pal(u32 color) {
    set_second_font_clut(0);
    set_second_font_color(color);
}
