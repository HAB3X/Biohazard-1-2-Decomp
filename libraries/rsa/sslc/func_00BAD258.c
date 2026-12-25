// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAD258.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   crypto_sslc_digest_update: feeds data into the digest, through HMAC_Update for an HMAC context (type 3) and
   EVP_DigestUpdate otherwise.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD258.c.
   Words: HMAC: a fingerprint mixed with a secret key, so only the key holder can make or check it; digest: a
   fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/rcom_digest.h"

extern void HMAC_Update(HmacContext *ctx, const u8 *data, int length);

extern void EVP_DigestUpdate(void *ctx, const void *data, u32 length);

/* Feeds more data into a fingerprint sum on a working record, keyed or plain. Out: 0.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in sslc_lib_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAD258.c func_00BAD258
s32 crypto_sslc_digest_update(RcomDigest *ctx, const u8 *data, s32 length) {
    if (ctx->type == 3) {
        HMAC_Update(ctx->state.hmac, data, length);
    } else {
        EVP_DigestUpdate(ctx->state.plain->digest, data, length);
    }
    return 0;
}
