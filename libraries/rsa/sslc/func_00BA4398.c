// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA4398.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   bn_zexpand: raises the number's word array to at least words entries, zeroing the new ones, without changing its
   length.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   - @bug: a mistake in the original code, kept because the game has it.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The shared headers below still use the address names (func_...) of the decomp the code came from; these lines
   turn them into the library's own names. */
#define func_00BA45C8 bn_expand2
#include "http/bignum.h"

/* Makes a big number at least `words` pieces (64 bits each) long, growing its memory when needed and filling the new
   pieces with zeros.
   @bug: it never checks whether growing the memory (bn_expand2) worked; when it fails, the zeros are written past the
   end of the old memory.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA4398.c func_00BA4398
void bn_zexpand(BIGNUM *number, int words) {
    int i;
    if (number->top < words) {
        if (number->max < words) {
            bn_expand2(number, words);
        }
        for (i = number->top; i < words; i++) {
            number->d[i] = 0;
        }
    }
}
