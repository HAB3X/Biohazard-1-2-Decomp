/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imei.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): finding the end of a dictionary page and moving its
   bytes.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imei.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

/* Finds the end of a dictionary page's entries (an entry is one reading with its words; each starts with its length):
   the first place whose length is 0. In: `p`, the page. Out: that place.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002419B0
u8 *end_page(u8 *p) {
    int n;

    n = ELEN(p);
    while (n != 0) {
        p += n;
        n = ELEN(p);
    }
    return p;
}

/* Moves a stretch of bytes inside a dictionary page towards its end or its start, to open a gap for a new word or
   close one. In: `from`, `end`, the stretch's first byte and the place just after it; `d`, how far (above 0 towards
   the end, below 0 towards the start). Moving towards the end copies from the last byte backwards, so nothing is
   overwritten before it is copied.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00241A00
void shiftpage(u8 *from, u8 *end, int d) {
    if (d > 0) {
        end--;
        while (end >= from) {
            end[d] = *end;
            end--;
        }
    } else if (d < 0) {
        while (from < end) {
            from[d] = *from;
            from++;
        }
    }
}
