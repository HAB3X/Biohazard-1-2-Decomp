// cc: ee-gcc2.9-991111 -O2
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD298.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAD298 crypto_sslc_digest_final
#define func_00BB1F80 EVP_DigestFinal
#define func_00BB5A38 HMAC_Final
#include "pes6/https/rcom_digest.h"

extern int func_00BB5A38(HmacContext *ctx, u8 *output, unsigned int *size);


// src: PES6 src/overlays/https/func_00BAD298.c func_00BAD298
s32 func_00BAD298(RcomDigest *ctx, u8 *output, unsigned int *size) {
    s32 result = 0;
    if (ctx->type == 3)
        result = func_00BB5A38(ctx->state.hmac, output, size) ? 0 : 10001;
    else
        func_00BB1F80(ctx->state.plain->digest, output, size);
    return result;
}
