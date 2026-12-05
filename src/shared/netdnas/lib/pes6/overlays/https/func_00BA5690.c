// cc: ee-gcc2.9-991111 -Os -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BA4338 func_006D4CD0
#define func_00BC0A88 func_006F0A40
#include "pes6/https/montgomery_state.h"

extern void func_00BA4338(BIGNUM *number);
extern void func_00BC0A88(void *allocation);

// src: PES6 src/overlays/https/func_00BA5690.c func_00BA5690
void func_006D6028(BN_MONT_CTX *ctx) {
    func_00BA4338(&ctx->RR);
    func_00BA4338(&ctx->N);
    func_00BA4338(&ctx->Ni);
    if (ctx->flags & 1)
        func_00BC0A88(ctx);
}
