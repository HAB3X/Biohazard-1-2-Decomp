// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: bn_zexpand. */

/* the donor headers' and sources' names for these */
#define func_00BA45C8 bn_expand2
#include "pes6/https/bignum.h"

// src: PES6 src/overlays/https/func_00BA4398.c func_00BA4398
void bn_zexpand(BIGNUM *number, int words) {
    int i;
    if (number->top < words) {
        if (number->max < words) {
            func_00BA45C8(number, words);
        }
        for (i = number->top; i < words; i++) {
            number->d[i] = 0;
        }
    }
}
