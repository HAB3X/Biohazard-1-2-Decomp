// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBA890_2.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: EVP_PKEY_get_DH.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA890.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a key pair, as far as this reaches it (SSLeay's EVP_PKEY) */
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ s32 pkey; /* the RSA, DSA or DH key */
    /* 0x10 */ s32 save_parameters;
} EvpPkey;

/* Gives the Diffie-Hellman key inside a key record, or 0 when it holds another kind.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA890.c func_00BBA890
s32 EVP_PKEY_get_DH(void *pkey) {
    s32 key;

    key = 0;
    if (pkey != NULL) {
        key = ((EvpPkey *)pkey)->pkey;
    }
    return key;
}
