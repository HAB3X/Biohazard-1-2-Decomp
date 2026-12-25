// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAE148.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE148.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

M2C_UNK HMAC_free(s32 *);

/* Frees a working record's fingerprint data, keyed or plain. Out: 0.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in crypto_access.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAE148.c func_00BAE148
s32 crypto_sslc_digest_ctx_final(SslcCryptoCtx *ctx) {
    s32 *hmac;

    hmac = (s32 *)ctx->data;
    if (hmac != NULL) {
        if (*hmac != 0) {
            *hmac = 0;
        }
        HMAC_free((s32 *)ctx->data);
        ctx->data = 0;
    }
    return 0;
}
