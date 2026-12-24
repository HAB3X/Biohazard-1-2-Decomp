// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA4CC0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_is_bit_set: tests bit n.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4CC0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Says whether one bit of a big number is set.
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
