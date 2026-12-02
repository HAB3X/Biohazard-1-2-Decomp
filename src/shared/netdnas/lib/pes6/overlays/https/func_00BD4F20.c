// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4F20.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C3FDC0 D_00758990
#define func_001C4698 func_00107AB8

#include "pes6/https/ssleay_091b_types.h"

extern int func_001C4698(const void *, const void *, size_t);
extern des_cblock D_00C3FDC0[16];

// src: PES6 src/overlays/https/func_00BD4F20.c func_00BD4F20
int func_00704B38(des_cblock *key) {
    int i;
    for (i = 0; i < 16; i++)
        if (func_001C4698(D_00C3FDC0[i], key, sizeof(des_cblock)) == 0)
            return 1;

    return 0;
}
