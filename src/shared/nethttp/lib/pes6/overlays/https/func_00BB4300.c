// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: EVP_CIPHER_CTX_cleanup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4300.c. */

/* the donor headers' and sources' names for these */
#define func_00BC0A88 R_free
#include "pes6/https/evp_cipher_state.h"

// src: PES6 src/overlays/https/func_00BB4300.c func_00BB4300
/* match: the calls go through labels so that gcc cannot use its built-in functions */
void *memset_call(void *, s32, u32) __asm__("memset");

void EVP_CIPHER_CTX_cleanup(CipherState *ctx) {
    if (ctx->cipher && ctx->cipher->cleanup) {
        ctx->cipher->cleanup(ctx);
    }
    if (ctx->algorithmData) {
        memset_call(ctx->algorithmData, 0, ctx->contextSize);
        func_00BC0A88(ctx->algorithmData);
        ctx->algorithmData = 0;
        ctx->contextSize = 0;
    }
    memset_call(ctx, 0, sizeof(*ctx));
}
