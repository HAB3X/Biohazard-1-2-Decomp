// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4ED8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C4DD10 odd_parity
#define func_00BD4ED8 des_check_parity

#include "pes6/https/ssleay_091b_types.h"

extern const unsigned char D_00C4DD10[256];

// src: PES6 src/overlays/https/func_00BD4ED8.c func_00BD4ED8
int func_00BD4ED8(des_cblock *key) {
    int i;
    for (i = 0; i < (sizeof(des_cblock)); i++) {
        if ((*key)[i] != D_00C4DD10[(*key)[i]])
            return 0;
    }

    return 1;
}
