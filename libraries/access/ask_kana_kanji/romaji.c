/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > romaji.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): turning a romaji request string into two-byte
   character codes.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   Games: File 1 JP/US + File 2 only. Versions: Japanese. */
#include "common.h"

extern u16 wdsbuf[];        /* the text widened to 16 bits */
extern u8 mem[];            /* the next buffer: wdsbuf ends here */

int func_005A3A40(u16 *src, int n, u16 *out, int *cnt);
int row_cell_to_two_byte_code(int c);

/* Request: turn text typed in Latin letters into full-width kana, without converting to words. In: `args`: args[0] the
   letters; args[1] where to put the kana (Shift-JIS). The request number just before `args` picks the kind of kana: 15
   for katakana, otherwise hiragana. Out: 0 when all the letters were used; otherwise the position, counted from 1, of
   the first letter that cannot form a kana.
   Converts args[0] (romaji) into two-byte codes at args[1], NUL-ended; args[-1] says whether the call is 0x0F, which
   picks the flag put on each byte. Returns 0, or 1 plus the number of characters read before one that could not be
   converted.
   match: !(!*src) keeps the byte test as a value, and p moves on before n is taken down.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
int convert_command_text_to_external_two_byte_romanization(int *args) {
    u8 *src = (u8 *)args[0];
    u8 *dst = (u8 *)args[1];
    u16 flag;
    u16 *p;
    u16 out[2];
    int cnt;
    int k;
    u16 *q;
    int n;
    u16 c;

    /* Step 1. Copy the letters into a work area, each marked with the kind of kana wanted. */
    if (args[-1] == 0xF) {
        flag = 0x4100;
    } else {
        flag = 0x4000;
    }
    p = wdsbuf;
    n = 0;
    while (!(!*src) && p < (u16 *)mem) {
        u8 b = *src++;

        *p++ = b | flag;
        n++;
    }
    /* Step 2. Turn the letters into kana a syllable at a time. A letter that makes nothing by itself is passed over. */
    for (p = wdsbuf; n > 0; ) {
        k = func_005A3A40(p, n, out, &cnt);
        if (k <= 0) {
            if (k != -1) {
                return p - wdsbuf + 1;
            }
            k = 1;
        }
        p += k;
        n -= k;
        q = out;
        /* Step 3. Write each kana as Shift-JIS. One hiragana with no shape of its own is written as its katakana
           form. */
        while (cnt-- != 0) {
            c = row_cell_to_two_byte_code(*q++);
            if (c == 0x82F2) {
                c = 0x8394;
            }
            dst[0] = c >> 8;
            dst[1] = c;
            dst += 2;
        }
    }
    *dst = 0;
    return 0;
}
