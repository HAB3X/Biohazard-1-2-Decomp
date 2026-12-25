// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAD7C8_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   crypto_sslc_null_cipher_decrypt: the null cipher copies its input.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern void *memcpy(void *dst, const void *src, u32 size);

/* The "no scrambling" method, other direction: copies the data across. Out: 0, or an error number.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in sslc_lib_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAD7C8.c func_00BAD7C8
s32 crypto_sslc_null_cipher_decrypt(void *context, const void *input, u32 size, void *out, u32 *outSize) {
    s32 result;

    if (memcpy(out, input, size)) {
        *outSize = size;
        result = 0;
    } else {
        result = 10001;
    }
    return result;
}
