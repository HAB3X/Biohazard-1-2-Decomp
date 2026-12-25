// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB5AC8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5AC8.c.
   Words: HMAC: a fingerprint mixed with a secret key, so only the key holder can make or check it. Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* an HMAC context, as far as this reaches it */
typedef struct {
    /* 0x00 */ s32 md;
    /* 0x04 */ s32 md_ctx;
    /* 0x08 */ s32 i_ctx;
    /* 0x0C */ s32 o_ctx;
} HmacCtx;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

M2C_UNK EVP_MD_CTX_init(s32);

/* Clears the three working parts of a keyed-fingerprint record and wipes the 64-byte key kept at byte 0x18.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing in the game calls it; it came with the
   library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB5AC8.c func_00BB5AC8
void HMAC_cleanup(void *ctx) {
    EVP_MD_CTX_init(((HmacCtx *)ctx)->md_ctx);
    EVP_MD_CTX_init(((HmacCtx *)ctx)->i_ctx);
    EVP_MD_CTX_init(((HmacCtx *)ctx)->o_ctx);
    memset_call(ctx + 0x18, 0, 0x40);
}
