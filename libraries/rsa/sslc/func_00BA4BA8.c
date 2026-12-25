// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA4BA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_set_bit: sets bit n, lengthening the number when needed.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4BA8.c.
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

extern BIGNUM *bn_expand2(BIGNUM *b, int words);

/* Sets bit `n` of a big number to 1 (bit 0 is the lowest; each piece holds 64 bits), growing the number with zero
   pieces when the bit lies beyond its end. Out: 1, or 0 when memory runs out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA4BA8.c func_00BA4BA8
int BN_set_bit(BIGNUM *a, int n) {
    int i;
    int j;
    int k;
    i = n / 64;
    j = n % 64;
    if (a->top <= i) {
        if ((((i + 1) <= a->max) ? (a) : (bn_expand2(a, i + 1))) == ((void *)0)) {
            return 0;
        }
        for (k = a->top; k < (i + 1); k++) {
            a->d[k] = 0;
        }

        a->top = i + 1;
    }
    a->d[i] |= 1L << j;
    return 1;
}
