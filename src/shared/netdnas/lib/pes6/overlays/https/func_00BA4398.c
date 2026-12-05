// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BA45C8 func_006D4F60
#include "pes6/https/bignum.h"

// src: PES6 src/overlays/https/func_00BA4398.c func_00BA4398
void func_006D4D30(BIGNUM *number, int words) {
    int i;
    if (number->top < words) {
        if (number->max < words)
            func_00BA45C8(number, words);
        for (i = number->top; i < words; i++)
            number->d[i] = 0;
    }
}
