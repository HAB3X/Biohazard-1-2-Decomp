// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BA4480 func_006D4E18
#include "pes6/https/montgomery_state.h"

extern void func_00BA4480(BIGNUM *number);

// src: PES6 src/overlays/https/func_00BA5648.c func_00BA5648
void func_006D5FE0(BN_MONT_CTX *ctx) {
    ctx->use_word = 0;
    ctx->ri = 0;
    func_00BA4480(&ctx->RR);
    func_00BA4480(&ctx->N);
    func_00BA4480(&ctx->Ni);
    ctx->flags = 0;
}
