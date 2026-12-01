// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4690.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA4490 BN_new
#define func_00BA4690 BN_dup
#define func_00BA46D0 BN_copy

#include "pes6/https/ssleay_091b_types.h"

extern BIGNUM *func_00BA4490();
extern BIGNUM *func_00BA46D0(BIGNUM *a, BIGNUM *b);


// src: PES6 src/overlays/https/func_00BA4690.c func_00BA4690
BIGNUM *func_00BA4690(BIGNUM *a) {
    BIGNUM *r;
    r = func_00BA4490();
    if (r == 0)
        return (void *)0;
    return (BIGNUM *)func_00BA46D0(r, a);
}
