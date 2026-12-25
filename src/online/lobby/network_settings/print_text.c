/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > print_text.c */
/* NETWK.BIN: printing text with the second font entry, for the network settings screens.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/sys/adxs03.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "print_text_decls.h"

void set_active_font_cursor_xy_second_entry(s16 x, s16 y);

/* yn_printf: writes a line of text on the network settings screens. In: x and y, where on the screen (dots across
   and down); s, the text. ("yn" is Capcom's prefix for these screens.) Every label, message and setting the player
   reads on those screens is written by it.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_printf(s32 x, s32 y, char *s) {
    set_active_font_cursor_xy_second_entry(x, y);
    draw_formatted_default_font_text(s);
}

/* yn_set_pal: sets the colour of the text yn_printf writes after it. In: color, the colour (red, green, blue and
   see-through packed into one number). The settings screens call it before each line, for example to grey out an
   entry that cannot be used.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_set_pal(u32 color) {
    /* The font keeps several colour tables (palettes); table 0 is its plain one. Pick it, then the colour itself. */
    set_second_font_clut(0);
    set_second_font_color(color);
}
