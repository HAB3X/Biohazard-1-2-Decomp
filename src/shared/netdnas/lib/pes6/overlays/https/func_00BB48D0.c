// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_001C48E8 memset
#define func_00BC0A88 func_006F0A40
#include "pes6/https/hmac_state.h"

// src: PES6 src/overlays/https/func_00BB48D0.c func_00BB48D0
void func_006E4D98(RcomEvpDigest *ctx) {
    if (ctx->state) {
        func_001C48E8(ctx->state, 0, ctx->stateSize);
        func_00BC0A88(ctx->state);
    }
    func_00BC0A88(ctx);
}
