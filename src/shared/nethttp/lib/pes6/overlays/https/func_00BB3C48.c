// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3C48.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BB3C48 EVP_CIPHER_CTX_init
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#include "pes6/https/evp_cipher_state.h"

// src: PES6 src/overlays/https/func_00BB3C48.c func_00BB3C48
void * func_001C48E8__as_memset(void *, s32, u32) __asm__("memset");
s32 func_00BB3C48(CipherState *ctx) {
    ctx->used = 0;
    ctx->encrypt = 1;
    func_001C48E8__as_memset(ctx->originalIv, 0, 32);
    func_001C48E8__as_memset(ctx->iv, 0, 32);
    func_001C48E8__as_memset(ctx->buffer, 0, 32);
    ctx->position = 0;
    if (ctx->cipher && ctx->contextSize != ctx->cipher->contextSize) {
        if (ctx->algorithmData) {
            func_001C48E8__as_memset(ctx->algorithmData, 0, ctx->contextSize);
            func_00BC0A88(ctx->algorithmData);
        }
        ctx->algorithmData = func_00BC0A38(ctx->cipher->contextSize);
        if (!ctx->algorithmData) {
            func_00BB3380(6, 108, 33, 0, 0);
            return 0;
        }
        ctx->contextSize = ctx->cipher->contextSize;
    }
    if (ctx->algorithmData)
        func_001C48E8__as_memset(ctx->algorithmData, 0, ctx->contextSize);
    ctx->total = ctx->flags = 0;
    return 1;
}
