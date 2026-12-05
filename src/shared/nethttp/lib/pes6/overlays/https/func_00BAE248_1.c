// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_rsa_ctx_final.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE248.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

M2C_UNK PK_CTX_free(s32);

// src: PES6 src/overlays/https/func_00BAE248.c func_00BAE248
s32 crypto_sslc_rsa_ctx_final(SslcCryptoCtx *ctx) {
    s32 temp_a0;

    temp_a0 = ctx->data;
    if (temp_a0 != 0) {
        PK_CTX_free(temp_a0);
    }
    return 0;
}
