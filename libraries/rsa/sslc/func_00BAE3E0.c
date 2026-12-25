// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAE3E0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE3E0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a random generator's context, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s32 unk_14;
} RandCtx;

/* Answers a question about the source of random numbers. Out: 0, or an error number for an unknown question.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in crypto_access.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAE3E0.c func_00BAE3E0
s32 crypto_sslc_random_get_info(void **ctx, s32 id, s32 *value) {
    s32 status;

    status = 0;
    /* Question 0xC (12) reads the word at byte 0x14 of the source's record (unk_14; what it holds is not known yet).
       Any other question gives 0x2722 (10018), the code for a question these functions do not know. */
    if (id == 0xC) {
        *value = ((RandCtx *)*ctx)->unk_14;
    } else {
        status = 0x2722;
    }
    return status;
}
