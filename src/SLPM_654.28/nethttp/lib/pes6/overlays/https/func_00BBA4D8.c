// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA4D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA4AE0 BN_cmp
#define func_00BBA4D8 EVP_PKEY_cmp_parameters

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BA4AE0(BIGNUM *a, BIGNUM *b);


// src: PES6 src/overlays/https/func_00BBA4D8.c func_00BBA4D8
int func_00BBA4D8(EVP_PKEY *a, EVP_PKEY *b) {
    if ((a->type == 116) && (b->type == 116)) {
        if ((func_00BA4AE0(a->pkey.dsa->p, b->pkey.dsa->p) ||
             func_00BA4AE0(a->pkey.dsa->q, b->pkey.dsa->q)) ||
            func_00BA4AE0(a->pkey.dsa->g, b->pkey.dsa->g))
            return 1;
        return 0;
    }
    return -1;
}
