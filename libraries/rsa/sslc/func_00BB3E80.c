// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB3E80.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_DecryptInit: selects the cipher if one is given and sets it up for decryption.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3E80.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3B50 EVP_CIPHER_CTX_set_cipher
#define func_00BB3E80 EVP_DecryptInit
#include "http/evp_cipher_state.h"

/* Starts unscrambling: sets the method (when given) and hands it the key and starting value. Out: 1, or 0 on
   failure.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by crypto_sslc_decrypt_init and
   EVP_CipherInit.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB3E80.c func_00BB3E80
s32 EVP_DecryptInit(CipherState *ctx, const PalCipher *cipher, const u8 *key, const u8 *iv) {
    if (cipher && !EVP_CIPHER_CTX_set_cipher(ctx, cipher)) {
        return 0;
    }
    ctx->cipher->init(ctx, key, iv, 0);
    ctx->used = ctx->encrypt = 0;
    return 1;
}
