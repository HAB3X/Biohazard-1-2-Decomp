/* FILE 2 ONLY | engine > text > tagged_text_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   engine/memory_cards/, renamed and pointed at File 2's own callees and data. The declarations and
   notes below are that file's.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "collection_f2.h"
#include "engine_text_f2_decls.h"

s32 classify_font_char_span(char *s);

/* draw_tagged_text_line: writes a line of text that can change colour part-way through.

   The text may hold tags in angle brackets: "<C3>" switches to colour 3 for what follows. In: x and y, where on the
   screen; s, the text; max, 0 to write it all, or a number of letters to stop after (used to make text appear letter
   by letter). Out: how many letters were written when it stopped at max; otherwise 0. It works through the text
   piece by piece: a tag changes the colour; a run of plain text is written, whole when max is 0, or one letter at a
   time (a Japanese letter is two bytes) while counting. File 2's network screens (MsgLine_Draw, MsgText_DrawLine,
   Yn_PrintSlotLine) call it each frame they show a message.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 draw_tagged_text_line(s32 x, s32 y, char *s, s32 max) {
    char text[140];
    char one[4];
    s32 i;
    s32 n;
    char *p;
    s32 count;
    char *q;

    /* Start at the given place and work through the text. */
    count = 0;
    set_active_font_cursor_xy(x, y);
    while (*s != 0) {
        /* Not a tag: take the run of letters up to the next tag. */
        if ((p = copy_angle_tag_contents(s, text)) == NULL) {
            s = copy_font_char_run(s, text);
            /* No letter limit: draw the whole run at once. */
            if (max == 0) {
                draw_text_no_shadow(text);
            } else {
                /* A limit: draw one letter at a time, counting, and stop at the limit. A letter takes 1 to 3
                   bytes; classify_font_char_span's answer says how many (the "& 3" keeps just that count). */
                p = text;
                q = one;
                while ((u8)*p != 0) {
                    n = classify_font_char_span(p) & 3;
                    for (i = 0; i < n; i++) {
                        *q++ = *p++;
                    }
                    *q = 0;
                    draw_text_no_shadow(one);
                    count++;
                    q = one;
                    if (count >= max) {
                        return count;
                    }
                }
            }
        /* A tag: it sets the colour of what follows. */
        } else {
            apply_color_tag_palette((u8 *)text);
            s = p;
        }
    }
    return 0;
}
