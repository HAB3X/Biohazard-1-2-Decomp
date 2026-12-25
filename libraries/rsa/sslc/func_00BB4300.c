// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB4300.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_CIPHER_CTX_cleanup: runs the cipher's cleanup, wipes and frees its private data and clears the context.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4300.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BC0A88 R_free
#include "http/evp_cipher_state.h"

// src: PES6 src/overlays/https/func_00BB4300.c func_00BB4300
/* match: the calls go through labels so that gcc cannot use its built-in functions */
void *memset_call(void *, s32, u32) __asm__("memset");

/* Wipes a scrambling working record, letting its method tidy up first.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by EVP_CIPHER_CTX_free.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void EVP_CIPHER_CTX_cleanup(CipherState *ctx) {
    if (ctx->cipher && ctx->cipher->cleanup) {
        ctx->cipher->cleanup(ctx);
    }
    if (ctx->algorithmData) {
        memset_call(ctx->algorithmData, 0, ctx->contextSize);
        R_free(ctx->algorithmData);
        ctx->algorithmData = 0;
        ctx->contextSize = 0;
    }
    memset_call(ctx, 0, sizeof(*ctx));
}
