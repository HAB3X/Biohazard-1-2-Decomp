// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB48D0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB48D0.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a digest context, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 size;
    /* 0x0C */ s32 *md_data;
} EvpMdCtx;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

M2C_UNK R_free(s32 *);

/* Wipes and frees a fingerprint working record.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by HMAC_new, HMAC_free and 5 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB48D0.c func_00BB48D0
void EVP_MD_CTX_free(s32 *ctx) {
    s32 *mdData;

    mdData = ((EvpMdCtx *)ctx)->md_data;
    if (mdData != NULL) {
        memset_call(mdData, 0, ((EvpMdCtx *)ctx)->size);
        R_free(((EvpMdCtx *)ctx)->md_data);
    }
    R_free(ctx);
}
