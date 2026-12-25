// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB2A80.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_ENCODE_CTX_new: allocates a cleared base64 context.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2A80.c.
   Words: error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the
   function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number).
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

extern void ERR_put_error(s32, s32, s32, s32, s32);

s32 *R_malloc(M2C_UNK);

/* Makes an empty base-64 working record. Out: the record, or nothing with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB2A80.c func_00BB2A80
s32 *EVP_ENCODE_CTX_new(void) {
    s32 *ctx;

    /* The record is 0x60 (96) bytes, cleared. */
    ctx = R_malloc(0x60);
    if (ctx == NULL) {
        /* Error report 6/114/33 (EVP): out of memory. */
        ERR_put_error(6, 0x72, 0x21, 0, 0);
        return NULL;
    }
    memset_call(ctx, 0, 0x60);
    return ctx;
}
