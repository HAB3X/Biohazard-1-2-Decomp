// cc: ee-gcc2.9-991111 -O2
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_digest_final.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD298.c. */

/* the donor headers' and sources' names for these */
#define func_00BB1F80 EVP_DigestFinal
#include "pes6/https/rcom_digest.h"

extern int HMAC_Final(HmacContext *ctx, u8 *output, unsigned int *size);

// src: PES6 src/overlays/https/func_00BAD298.c func_00BAD298
s32 crypto_sslc_digest_final(RcomDigest *ctx, u8 *output, unsigned int *size) {
    s32 result = 0;
    if (ctx->type == 3) {
        result = HMAC_Final(ctx->state.hmac, output, size) ? 0 : 10001;
    } else {
        func_00BB1F80(ctx->state.plain->digest, output, size);
    }
    return result;
}
