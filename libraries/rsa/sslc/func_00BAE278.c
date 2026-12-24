// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAE278.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_dh_get_info.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE278.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

s32 PK_get_info(s32, M2C_UNK, M2C_UNK, s32);

/* Answers question number 1 about a Diffie-Hellman record (the size of its numbers). Out: 0, or the "not supported"
   error number for other questions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAE278.c func_00BAE278
s32 crypto_sslc_dh_get_info(SslcCryptoCtx *ctx, s32 id, s32 out) {
    if (id == 1) {
        return PK_get_info(ctx->data, 0x103, 0, out);
    }
    return 0x2722;
}
