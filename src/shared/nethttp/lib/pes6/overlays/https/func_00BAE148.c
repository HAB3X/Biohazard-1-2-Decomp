// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_digest_ctx_final.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE148.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

M2C_UNK HMAC_free(s32 *);

// src: PES6 src/overlays/https/func_00BAE148.c func_00BAE148
s32 crypto_sslc_digest_ctx_final(SslcCryptoCtx *ctx) {
    s32 *temp_v1;

    temp_v1 = (s32 *)ctx->data;
    if (temp_v1 != NULL) {
        if (*temp_v1 != 0) {
            *temp_v1 = 0;
        }
        HMAC_free((s32 *)ctx->data);
        ctx->data = 0;
    }
    return 0;
}
