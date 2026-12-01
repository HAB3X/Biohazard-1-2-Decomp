// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4EA0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BD4EA0 des_set_odd_parity

#include "pes6/https/ssleay_091b_types.h"

extern const unsigned char odd_parity[256];


// src: PES6 src/overlays/https/func_00BD4EA0.c func_00BD4EA0
void func_00BD4EA0(des_cblock *key) {
    int i;
    for (i = 0; i < (sizeof(des_cblock)); i++)
        (*key)[i] = odd_parity[(*key)[i]];
}
