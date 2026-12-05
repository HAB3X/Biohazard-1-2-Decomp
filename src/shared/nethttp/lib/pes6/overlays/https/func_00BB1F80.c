// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: EVP_DigestFinal.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1F80.c. */

/* the donor headers' and sources' names for these */
#define func_00BB1F80 EVP_DigestFinal
#include "pes6/https/rcom_digest.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
void *memset_call(void *buffer, s32 value, u32 size) __asm__("memset");

extern void *memset_call(void *buffer, s32 value, u32 size);

// src: PES6 src/overlays/https/func_00BB1F80.c func_00BB1F80
void func_00BB1F80(RcomEvpDigest *ctx, u8 *output, u32 *size) {
    ctx->method->final(output, ctx->state);
    if (size) {
        *size = ctx->method->md_size;
    }
    memset_call(ctx->state, 0, ctx->stateSize);
}
