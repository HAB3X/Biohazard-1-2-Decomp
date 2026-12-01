// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4AE0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA4AE0 BN_cmp

#include "pes6/https/ssleay_091b_types.h"


// src: PES6 src/overlays/https/func_00BA4AE0.c func_00BA4AE0
int func_00BA4AE0(BIGNUM *a, BIGNUM *b) {
    int i;
    int gt;
    int lt;
    unsigned long t1;
    unsigned long t2;
    if ((a == 0) || (b == 0)) {
        if (a != 0)
            return -1;
        else if (b != 0)
            return 1;
        else
            return 0;
    };
    if (a->neg != b->neg) {
        if (a->neg)
            return -1;
        else
            return 1;
    }
    if (a->neg == 0) {
        gt = 1;
        lt = -1;
    } else {
        gt = -1;
        lt = 1;
    }
    if (a->top > b->top)
        return gt;
    if (a->top < b->top)
        return lt;
    for (i = a->top - 1; i >= 0; i--) {
        t1 = a->d[i];
        t2 = b->d[i];
        if (t1 > t2)
            return gt;
        if (t1 < t2)
            return lt;
    }

    return 0;
}
