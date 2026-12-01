// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA490.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BBA490 EVP_PKEY_missing_parameters

#include "pes6/https/ssleay_091b_types.h"


// src: PES6 src/overlays/https/func_00BBA490.c func_00BBA490
int func_00BBA490(EVP_PKEY *pkey) {
    if (pkey->type == 116) {
        DSA *dsa;
        dsa = pkey->pkey.dsa;
        if (((dsa->p == 0) || (dsa->q == 0)) || (dsa->g == 0))
            return 1;
    }
    return 0;
}
