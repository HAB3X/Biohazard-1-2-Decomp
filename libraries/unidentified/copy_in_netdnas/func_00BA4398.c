// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > unidentified > copy in netdnas > func_00BA4398.c */
/* netdnas: zero-fills a big number's words above its top up to the asked count, growing it first.
   Games: File 1 JP/US + File 2 only. Versions: Japanese. */

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_00BA45C8 func_006D4F60 /* bn_expand2 */

#include "http/bignum.h"

/* likely: bn_zexpand (high; same instructions as nethttp's bn_zexpand; name held: already a symbol of the game) */
/* Fills a big number's unused upper words with zeros up to a wanted length, growing its storage first if it is too
   short. (A "big number" is a whole number too large for the processor, kept as a row of 32-bit words; encryption
   uses them.) In: `number`; `words`, the wanted length.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
/* Makes a big number (one held as a list of 32-bit pieces, for encryption sums) at least a wanted number of pieces
   long, filling the new top pieces with zeros and growing its memory first if needed. In: `number`; `words`, the
   length wanted.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BA4398.c func_00BA4398
void func_006D4D30(BIGNUM *number, int words) {
    int i;
    if (number->top < words) {
        if (number->max < words) {
            func_006D4F60(number, words);
        }
        for (i = number->top; i < words; i++) {
            number->d[i] = 0;
        }
    }
}
