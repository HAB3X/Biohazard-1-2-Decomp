// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5600.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA5600 BN_MONT_CTX_new
#define func_00BA5648 BN_MONT_CTX_init
#define func_00BC0A38 R_malloc

#include "pes6/https/ssleay_091b_types.h"

extern void *func_00BC0A38(size_t __size);
typedef struct bn_mont_ctx_st {
    int use_word;
    int ri;
    BIGNUM RR;
    BIGNUM N;
    BIGNUM Ni;
    unsigned long n0;
    int flags;
} BN_MONT_CTX;
extern void func_00BA5648(BN_MONT_CTX *ctx);


// src: PES6 src/overlays/https/func_00BA5600.c func_00BA5600
BN_MONT_CTX *func_00BA5600() {
    BN_MONT_CTX *ret;
    if ((ret = (BN_MONT_CTX *)func_00BC0A38(sizeof(BN_MONT_CTX))) == 0)
        return (void *)0;
    func_00BA5648(ret);
    ret->flags = 0x01;
    return ret;
}
