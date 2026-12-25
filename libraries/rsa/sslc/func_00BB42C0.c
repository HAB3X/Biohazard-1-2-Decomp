// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB42C0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB42C0.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/m2c.h"

/* a cipher context, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x78];
    /* 0x78 */ void *cipher_data;
} EvpCipherCtx;

extern void EVP_CIPHER_CTX_cleanup(s32 *);

/* Empties and frees a scrambling working record.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by crypto_sslc_cipher_ctx_init,
   crypto_sslc_cipher_ctx_final and 1 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB42C0.c func_00BB42C0
void EVP_CIPHER_CTX_free(void *ctx) {
    void *cipherData;

    EVP_CIPHER_CTX_cleanup(ctx);
    cipherData = ((EvpCipherCtx *)ctx)->cipher_data;
    if (cipherData != NULL) {
        R_free(cipherData);
    }
    R_free(ctx);
}
