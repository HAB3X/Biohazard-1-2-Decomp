// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBEF18.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   pk_rsa_verify: decrypts a signature with the public key and compares the end of the result with the expected
   bytes, reporting the answer in matches.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBEF18.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef struct CryptoKey CryptoKey;

extern void *R_malloc(u32 bytes);

extern void R_free(void *data);

extern s32 pk_rsa_public_decrypt_sslc(CryptoKey *key, s32 mode, u8 *output, u32 *outputLength, u32 capacity,
                                      const u8 *input, u32 inputLength, s32 options);

extern int memcmp(const void *, const void *, u32);

/* Checks an RSA signature: undoes it with the public key and compares the end of the result with the expected bytes.
   Out: 0 when the step ran (whether it fits goes in `matches`), or an error number.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Nothing in the game calls it; it came with
   the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBEF18.c func_00BBEF18
s32 pk_rsa_verify(CryptoKey *key, s32 unused, const u8 *input, u32 *matches, u32 inputSize, const u8 *suffix,
                  u32 suffixSize, s32 options) {
    s32 result = 1;
    u8 *output = R_malloc(inputSize);
    u32 length;
    u32 equal = 0;
    if (output) {
        result = pk_rsa_public_decrypt_sslc(key, 4, output, &length, inputSize, input, inputSize, options);
        if (result == 0 && suffixSize <= length) {
            equal = memcmp(suffix, output + (length - suffixSize), suffixSize) == 0;
        }
    }
    if (matches) {
        *matches = equal;
    }
    if (output) {
        R_free(output);
    }
    return result;
}
