// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4CC0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA4CC0 BN_is_bit_set

#include "pes6/https/ssleay_091b_types.h"


// src: PES6 src/overlays/https/func_00BA4CC0.c func_00BA4CC0
int func_00BA4CC0(BIGNUM *a, int n) {
    int i;
    int j;
    if (n < 0)
        return 0;
    i = n / 64;
    j = n % 64;
    if (a->top <= i)
        return 0;
    return (a->d[i] & (((unsigned long)1) << j)) ? (1) : (0);
}
