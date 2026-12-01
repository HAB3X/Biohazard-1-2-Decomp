// cc: ee-gcc2.9-991111 -O2
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD258.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAD258 crypto_sslc_digest_update
#define func_00BB1F50 EVP_DigestUpdate
#define func_00BB5A30 HMAC_Update
#include "pes6/https/rcom_digest.h"

extern void func_00BB5A30(HmacContext *ctx, const u8 *data, int length);
extern void func_00BB1F50(void *ctx, const void *data, u32 length);


// src: PES6 src/overlays/https/func_00BAD258.c func_00BAD258
s32 func_00BAD258(RcomDigest *ctx, const u8 *data, s32 length) {
    if (ctx->type == 3)
        func_00BB5A30(ctx->state.hmac, data, length);
    else
        func_00BB1F50(ctx->state.plain->digest, data, length);
    return 0;
}
