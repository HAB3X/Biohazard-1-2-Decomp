// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA61D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_mul_word: multiplies a number by one word, growing it for the carry.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA61D0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern unsigned long bn_mul_words(unsigned long *rp, unsigned long *ap, int num, unsigned long w);

extern BIGNUM *bn_expand2(BIGNUM *b, int words);

/* Multiplies a big number by one ordinary number, adding a new top piece for any carry left over. Out: 1, or 0 when
   memory runs out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA61D0.c func_00BA61D0
int BN_mul_word(BIGNUM *a, unsigned long w) {
    unsigned long carry;
    if (a->top) {
        carry = bn_mul_words(a->d, a->d, a->top, w);
        if (carry) {
            if ((((a->top + 1) <= a->max) ? (a) : (bn_expand2(a, a->top + 1))) == 0) {
                return 0;
            }
            a->d[a->top++] = carry;
        }
    }
    return 1;
}
