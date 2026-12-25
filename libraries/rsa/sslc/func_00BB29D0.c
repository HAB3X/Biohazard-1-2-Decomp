// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB29D0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB29D0.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a cipher context, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x78];
    /* 0x78 */ void *cipher_data;
} EvpCipherCtx;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
void *memcpy_call(void *, void *, u32) __asm__("memcpy");

extern void *memcpy_call(void *, void *, u32);

extern s32 EVP_CIPHER_CTX_key_length(void *);

extern void RC4_set_key(void *, s32, s32);

/* Sets RC4 up with a key.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in sslc_lib_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB29D0.c func_00BB29D0
void rc4_init_key(s32 ctx, s32 key) {
    void *cipherData;

    cipherData = ((EvpCipherCtx *)ctx)->cipher_data;
    if (key != 0) {
        memcpy_call(cipherData, (void *)key, EVP_CIPHER_CTX_key_length((void *)ctx));
    }
    RC4_set_key(cipherData + 0x10, EVP_CIPHER_CTX_key_length((void *)ctx), (s32)cipherData);
}
