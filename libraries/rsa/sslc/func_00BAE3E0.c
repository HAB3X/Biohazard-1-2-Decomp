// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAE3E0.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_random_get_info.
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
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAE3E0.c func_00BAE3E0
s32 crypto_sslc_random_get_info(void **ctx, s32 id, s32 *value) {
    s32 status;

    status = 0;
    if (id == 0xC) {
        *value = ((RandCtx *)*ctx)->unk_14;
    } else {
        status = 0x2722;
    }
    return status;
}
