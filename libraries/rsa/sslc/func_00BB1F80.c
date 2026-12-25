// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB1F80.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_DigestFinal: writes the digest and its size and wipes the state.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1F80.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BB1F80 EVP_DigestFinal
#include "http/rcom_digest.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
void *memset_call(void *buffer, s32 value, u32 size) __asm__("memset");

extern void *memset_call(void *buffer, s32 value, u32 size);

/* Finishes a fingerprint sum: writes the fingerprint and, when asked, its length.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by crypto_sslc_digest_final, md_bytes and 1
   more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB1F80.c func_00BB1F80
void EVP_DigestFinal(RcomEvpDigest *ctx, u8 *output, u32 *size) {
    ctx->method->final(output, ctx->state);
    if (size) {
        *size = ctx->method->md_size;
    }
    memset_call(ctx->state, 0, ctx->stateSize);
}
