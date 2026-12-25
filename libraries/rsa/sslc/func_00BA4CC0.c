// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA4CC0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_is_bit_set: tests bit n.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4CC0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Says whether bit `n` of a big number is 1 (bit 0 is the lowest; 64 bits a piece). Out: 1 when it is; 0 when not or
   when `n` lies outside the number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA4CC0.c func_00BA4CC0
int BN_is_bit_set(BIGNUM *a, int n) {
    int i;
    int j;
    if (n < 0) {
        return 0;
    }
    i = n / 64;
    j = n % 64;
    if (a->top <= i) {
        return 0;
    }
    return (a->d[i] & (((unsigned long)1) << j)) ? (1) : (0);
}
