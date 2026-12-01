// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4490.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA4490 BN_new
#define func_00BC0A38 R_malloc

#include "pes6/https/ssleay_091b_types.h"
extern void *func_00BC0A38(unsigned int size);

// src: PES6 src/overlays/https/func_00BA4490.c func_00BA4490
BIGNUM *func_00BA4490(void) {
    BIGNUM *ret = func_00BC0A38(sizeof(*ret));
    BIGNUM *result = 0;
    if (ret) {
        ret->top = 0;
        ret->flags = 1;
        ret->neg = 0;
        ret->max = 0;
        ret->d = 0;
        result = ret;
    }
    return result;
}
