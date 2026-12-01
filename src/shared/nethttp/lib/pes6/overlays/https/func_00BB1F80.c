// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1F80.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB1F80 EVP_DigestFinal

#include "pes6/https/rcom_digest.h"

void * func_001C48E8__as_memset(void *buffer, s32 value, u32 size) __asm__("memset");
extern void *func_001C48E8__as_memset(void *buffer, s32 value, u32 size);


// src: PES6 src/overlays/https/func_00BB1F80.c func_00BB1F80
void func_00BB1F80(RcomEvpDigest *ctx, u8 *output, u32 *size) {
    ctx->method->final(output, ctx->state);
    if (size)
        *size = ctx->method->md_size;
    func_001C48E8__as_memset(ctx->state, 0, ctx->stateSize);
}
