// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3E08.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA3780 BN_div
#define func_00BA3E08 BN_mod

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BA3780(BIGNUM *dv, BIGNUM *rm, BIGNUM *num, BIGNUM *divisor, BN_CTX *ctx);


// src: PES6 src/overlays/https/func_00BA3E08.c func_00BA3E08
int func_00BA3E08(BIGNUM *rem, BIGNUM *m, BIGNUM *d, BN_CTX *ctx) {
    return func_00BA3780((void *)0, rem, m, d, ctx);
}
