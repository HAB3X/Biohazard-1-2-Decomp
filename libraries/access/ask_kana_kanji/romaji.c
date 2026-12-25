/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > romaji.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): turning a romaji request string into two-byte
   character codes.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "common.h"

extern u16 wdsbuf[];        /* the text widened to 16 bits */
extern u8 mem[];            /* the next buffer: wdsbuf ends here */

int to_roman(u16 *src, int n, u16 *out, int *cnt);
int ask_jis2sjis(int c);

/* Requests 15 and 16: turn text typed in Latin letters into full-width kana, without converting to words (MH1's name:
   "R" for romaji, the Latin spelling of Japanese; "strconv", convert a text). In: `args`, the request's values: the
   letters, then where to put the kana (in the game's Shift-JIS code). The request number, kept just before the values
   in memory, picks the kind of kana: 15 for katakana, 16 for hiragana. None of the game's request helpers sends 15 or
   16, so the game never runs this. Out: 0 when all the letters were used; otherwise the position, counted from 1, of
   the first letter that cannot form a kana.
   Code note: the test for the text's end and the order of two counting steps are written oddly only so the code
   rebuilds the game's exact bytes; the game works the same.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int api_Rstrconv(int *args) {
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

    /* Step 1. Copy the letters into a work area, each with 0x4000 added (a typed letter) and 0x100 more for katakana
       (see to_zenkaku). */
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
    /* Step 2. Turn the letters into kana a syllable at a time (to_roman). When to_roman answers -1 (one letter left
       that already makes a kana: a lone "n", or a letter of kind 0xA or 0xB), that kana counts as one letter used and
       step 3 writes it. Any other answer of 0 or less stops here with that letter's position. */
    for (p = wdsbuf; n > 0; ) {
        k = to_roman(p, n, out, &cnt);
        if (k <= 0) {
            if (k != -1) {
                return p - wdsbuf + 1;
            }
            k = 1;
        }
        p += k;
        n -= k;
        q = out;
        /* Step 3. Write each kana in Shift-JIS. Hiragana "vu" (0x82F2) is written as katakana "vu" (0x8394). */
        while (cnt-- != 0) {
            c = ask_jis2sjis(*q++);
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
