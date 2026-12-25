// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAD690_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   crypto_sslc_decrypt_init: starts decryption on the cipher's EVP context with a new key and IV; 10023 for a key of
   the wrong length.
   Words: EVP: SSL-C's one front door to every scrambling and fingerprint method; cipher: one way of scrambling data
   with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3E00 EVP_DecryptInit
#include "http/cipher_adapter.h"

/* Starts unscrambling on a working record with a key and starting value. Out: 0; 10023 for a key of the wrong
   length; 10001 on failure.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in sslc_lib_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAD690.c func_00BAD690
s32 crypto_sslc_decrypt_init(RcomCipher *context, const CipherBytes *key, const CipherBytes *iv) {
    const u8 *bytes = key ? key->bytes : 0;

    if (key && bytes && key->length != context->cipher->flags) {
        return 10023;
    }
    return EVP_DecryptInit(context->cipher, 0, bytes, iv->bytes) ? 0 : 10001;
}
