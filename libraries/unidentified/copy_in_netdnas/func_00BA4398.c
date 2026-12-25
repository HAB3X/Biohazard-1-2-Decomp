// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > unidentified > copy in netdnas > func_00BA4398.c */
/* netdnas: zero-fills a big number's words above its top up to the asked count, growing it first.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_00BA45C8 func_006D4F60 /* bn_expand2 */

#include "http/bignum.h"

/* Most likely OpenSSL's bn_zexpand: nethttp's bn_zexpand is the same instructions. It keeps its place-in-memory name
   because the game already has a function of that name. func_006D4F60 is bn_expand2 (grows the number's memory). */
/* Makes a big number (one held as a list of 32-bit pieces, for encryption sums) at least a wanted number of pieces
   long, filling the new top pieces with zeros and growing its memory first if needed. The online disc check's
   encryption uses it. In: `number`; `words`, the length wanted.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA4398.c func_00BA4398
void func_006D4D30(BIGNUM *number, int words) {
    int i;
    /* `top`: how many pieces are in use; `max`: how many fit in its memory; `d`: the pieces. */
    if (number->top < words) {
        if (number->max < words) {
            func_006D4F60(number, words);
        }
        for (i = number->top; i < words; i++) {
            number->d[i] = 0;
        }
    }
}
