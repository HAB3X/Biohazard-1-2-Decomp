// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA61D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_mul_word: multiplies a number by one word, growing it for the carry.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA61D0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern unsigned long bn_mul_words(unsigned long *rp, unsigned long *ap, int num, unsigned long w);

extern BIGNUM *bn_expand2(BIGNUM *b, int words);

/* Multiplies a big number by one ordinary number. Out: 1, or 0 when memory runs out.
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
