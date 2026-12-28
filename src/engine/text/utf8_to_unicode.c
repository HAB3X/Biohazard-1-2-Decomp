// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2
/* BOTH GAMES | engine > text > utf8_to_unicode.c */
/* Reads UTF-8 text for drawing: utf82unicode takes one character (one to three bytes) from the text and returns
   its code, or -1 when the bytes are not valid (a first byte of 0x80 to 0xBF or 0xF0 and above, or a missing or
   wrong follow-on byte). font.c and the text width code call it for fonts that use UTF-8. From Street Fighter III
   3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/sf33rd/Source/PS2/mc/knjsub.c. It compiles to the same bytes as Outbreak's.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/knjsub.h"
#include "knjsub_work.h"

/* utf82unicode: reads the next letter from a text stored as UTF-8.

   UTF-8 is a way of storing any language's letters: an English letter is one byte (the smallest piece of memory,
   a number from 0 to 255), and other letters are two or three bytes, the first of which says how many follow. In:
   str, the place reached in the text, moved on past the letter. Out: the letter's number in Unicode (the world's
   list that gives every letter of every language its own number); -1 when the bytes do not make a proper letter (a
   follow-on byte where a first byte should be, a missing or wrong follow-on byte, or a four-byte letter, which the game
   does not handle). The steps: a byte under 128 (0x80) is the letter itself. A first byte of 192 to 223 (0xC0 to 0xDF)
   has one follow-on byte; the letter's number is built from the last 5 of the first byte's 8 on/off digits (bits) and
   the last 6 of the second's. A first byte of 224 to 239 (0xE0 to 0xEF) has two: 4 bits, then 6, then 6.
   classify_font_char_span and File 2's text measuring call it for each letter of UTF-8 text, when a screen with such a
   font draws or centres its text.
   Name: from Street Fighter III 3rd Strike's decomp.

   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c utf82unicode
s32 utf82unicode(const u8** str) {
    s32 code;
    s32 tmpa;
    s32 tmpb;

    code = **str;
    *str += 1;

#ifdef VERSION_F1_US_V2_00
    if (code > 0xBF) {
#else

    if (code > 0x7F) { /* 0x80 to 0xBF is not a first byte: it falls through to the -1 below */
#endif
        if ((code >= 0xC0) && (code < 0xE0)) {
            tmpa = **str;

            if (tmpa == 0) {
                return -1;
            }

            *str += 1;

            if (tmpa < 0x80 || tmpa > 0xBF) {
                return -1;
            }

            code = ((code & 0x1F) << 6) | (tmpa & 0x3F);
        } else if ((code >= 0xE0) && (code < 0xF0)) {
            tmpa = **str;

            if (tmpa == 0) {
                return -1;
            }

            *str += 1;

            if (tmpa < 0x80 || tmpa > 0xBF) {
                return -1;
            }

            tmpb = **str;

            if (tmpb == 0) {
                return -1;
            }

            *str += 1;

            if (tmpb < 0x80 || tmpb > 0xBF) {
                return -1;
            }

            code = (tmpb & 0x3F) | (((code & 0xF) << 12) | ((tmpa & 0x3F) << 6));
        } else {
            return -1;
        }
    }

    return code;
}




