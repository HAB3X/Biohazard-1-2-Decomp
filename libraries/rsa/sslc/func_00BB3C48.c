// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB3C48.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_CIPHER_CTX_init: resets a cipher context and (re)allocates the cipher's private data.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3C48.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); error report a/b/c: a note kept in
   a list for a developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048
   or more is one passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#include "http/evp_cipher_state.h"

// src: PES6 src/overlays/https/func_00BB3C48.c func_00BB3C48
/* match: the calls go through labels so that gcc cannot use its built-in functions */
void *memset_call(void *, s32, u32) __asm__("memset");

/* Clears a scrambling working record and gets it the memory its method needs. Out: 1, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by crypto_sslc_cipher_ctx_init and
   EVP_CIPHER_CTX_new.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 EVP_CIPHER_CTX_init(CipherState *ctx) {
    /* Reset the record: not in use, set to scramble, the starting values and the waiting block cleared (32 bytes
       each). */
    ctx->used = 0;
    ctx->encrypt = 1;
    memset_call(ctx->originalIv, 0, 32);
    memset_call(ctx->iv, 0, 32);
    memset_call(ctx->buffer, 0, 32);
    ctx->position = 0;
    /* The method needs a working area of its own size: when the old one is a different size, wipe and free it and get
       one of the right size. */
    if (ctx->cipher && ctx->contextSize != ctx->cipher->contextSize) {
        /* Clear the working area and the counts. */
        if (ctx->algorithmData) {
            memset_call(ctx->algorithmData, 0, ctx->contextSize);
            R_free(ctx->algorithmData);
        }
        ctx->algorithmData = R_malloc(ctx->cipher->contextSize);
        if (!ctx->algorithmData) {
            /* Error report 6/108/33 (EVP): out of memory. */
            ERR_put_error(6, 108, 33, 0, 0);
            return 0;
        }
        ctx->contextSize = ctx->cipher->contextSize;
    }
    if (ctx->algorithmData) {
        memset_call(ctx->algorithmData, 0, ctx->contextSize);
    }
    ctx->total = ctx->flags = 0;
    return 1;
}
