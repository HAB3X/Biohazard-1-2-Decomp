// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4300.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB4300 EVP_CIPHER_CTX_cleanup
#define func_00BC0A88 R_free
#include "pes6/https/evp_cipher_state.h"

// src: PES6 src/overlays/https/func_00BB4300.c func_00BB4300
void * func_001C48E8__as_memset(void *, s32, u32) __asm__("memset");
void func_00BB4300(CipherState *ctx) {
    if (ctx->cipher && ctx->cipher->cleanup)
        ctx->cipher->cleanup(ctx);
    if (ctx->algorithmData) {
        func_001C48E8__as_memset(ctx->algorithmData, 0, ctx->contextSize);
        func_00BC0A88(ctx->algorithmData);
        ctx->algorithmData = 0;
        ctx->contextSize = 0;
    }
    func_001C48E8__as_memset(ctx, 0, sizeof(*ctx));
}
