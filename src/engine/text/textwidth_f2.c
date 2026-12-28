/* FILE 2 ONLY | engine > text > textwidth_f2.c */
/* How wide a line of text is on screen, so that menus can centre it or fit it in a box. Part of the main program.
   Games: File 2 only.
   Versions: Japanese. */
#include "drawlist.h"
#include "sce.h"
#include "engine_text_decls.h"


/* measure_text_width: works out how wide a line of text will be on screen, so that menus can centre it or fit it
   in a box. The answer is in "cells": a cell is the width of one narrow letter, such as an English letter; a
   Japanese character is two cells wide.
   In: s, the text. With a font that uses the older text codes (the font's encoding not 2: one byte for each narrow
   letter) the width is the number of bytes. With a UTF-8 font (encoding 2, the code that can hold any language's
   letters) the function reads the text a character at a time. With a font that is not a full Unicode font (the
   font's unicode mark 0), a code under 16 (a control code, not a letter) counts 2 and an English letter or sign counts
   1; every other character, and with a full Unicode font every character, counts 1 when the font holds a narrow
   picture for it and 2 when it does not.
   What comes out: the width in cells. The COLLECTION, the item screen, the lists and the boot notice call it each frame
   they centre a line.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
s32 measure_text_width(const u8 *s) {
    s32 w;
    DrawList *dl = &gDrawList;
    const u8 *p;
    s32 c;

    if (gDrawList.encoding != 2) {
        return strlen((const char *)s);
    }
    p = s;
    w = 0;
    for (;;) {
        c = utf82unicode(&p);
        if (c == 0) {
            break;
        }
#ifdef VERSION_F1_PAL
        if (c == '\n') {
            w += 1;
            continue;
        }
#endif
        if (dl->unicode == 0) {
            if (c < 0x10) {
                w += 2;
                continue;
            }
            if (c < 0x80) {
                w += 1;
                continue;
            }
        }
        w += is_glyph_in_range(dl, lookup_font_codepoint(dl, c)) == 0 ? 2 : 1;
    }
    return w;
}
