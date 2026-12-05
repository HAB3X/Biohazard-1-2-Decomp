// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_001C48E8 memset
#define func_00BB48D0 func_006E4D98
#define func_00BC0A88 func_006F0A40
#include "pes6/https/hmac_state.h"

// src: PES6 src/overlays/https/func_00BB5708.c func_00BB5708
void func_006E56F8(HmacContext *ctx) {
    if (ctx->working)
        func_00BB48D0(ctx->working);
    if (ctx->inner)
        func_00BB48D0(ctx->inner);
    if (ctx->outer)
        func_00BB48D0(ctx->outer);
    func_001C48E8(ctx, 0, sizeof(*ctx));
    func_00BC0A88(ctx);
}
