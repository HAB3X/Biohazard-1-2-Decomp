/* File 2's own: a string's width in half-width cells on the main draw list. */
#include "drawlist.h"

s32 strlen(const char *s);
s32 utf82unicode(const u8 **str);
s32 lookup_font_codepoint_in_two_level_byte_page_map_with_optional_question_fallback_candidate(DrawList *dl, u32 c);
s32 func_001B5440(DrawList *dl, u32 glyph);

/* Width of s: its length unless the font is UTF-8; then 2 for a control character, 1 for ASCII (when the
   font doesn't map all of Unicode), else 1 for a glyph the font has and 2 for one it doesn't. */
s32 measure_text_width(const u8 *s) {
    s32 w;
    DrawList *dl = &D_0029CD80;
    const u8 *p;
    s32 c;

    if (D_0029CD80.encoding != 2) {
        return strlen((const char *)s);
    }
    p = s;
    w = 0;
loop:
    if ((c = utf82unicode(&p)) != 0) {
        if (dl->unicode == 0) {
            if (c < 0x10) {
                w += 2;
                goto loop;
            }
            if (c < 0x80) {
                w += 1;
                goto loop;
            }
        }
        w += func_001B5440(dl, lookup_font_codepoint_in_two_level_byte_page_map_with_optional_question_fallback_candidate(dl, c)) == 0 ? 2 : 1;
        goto loop;
    }
    return w;
}
