// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA8BA8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA3E08 BN_mod
#define func_00BA56E8 BN_mul
#define func_00BA5AC0 BN_sqr
#define func_00BA8BA8 BN_mod_mul

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BA3E08(BIGNUM *rem, BIGNUM *m, BIGNUM *d, BN_CTX *ctx);
extern int func_00BA56E8(BIGNUM *r, BIGNUM *a, BIGNUM *b, BN_CTX *ctx);
extern int func_00BA5AC0(BIGNUM *r, BIGNUM *a, BN_CTX *ctx);


// src: PES6 src/overlays/https/func_00BA8BA8.c func_00BA8BA8
int func_00BA8BA8(BIGNUM *ret, BIGNUM *a, BIGNUM *b, BIGNUM *m, BN_CTX *ctx) {
    BIGNUM *t;
    int r = 0;
    t = &ctx->bn[ctx->tos++];
    if (a == b) {
        if (!func_00BA5AC0(t, a, ctx))
            goto err;
    } else {
        if (!func_00BA56E8(t, a, b, ctx))
            goto err;
    }
    if (!func_00BA3E08(ret, t, m, ctx))
        goto err;
    r = 1;
err:
    ctx->tos--;

    return r;
}
