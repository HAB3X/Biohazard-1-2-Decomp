// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBA890_2.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA890.c.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a key pair, as far as this reaches it (SSLeay's EVP_PKEY) */
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ s32 pkey; /* the RSA, DSA or DH key */
    /* 0x10 */ s32 save_parameters;
} EvpPkey;

/* Gives the key inside a key record, taken to be a Diffie-Hellman key (the kind is not checked), or 0 for no
   record.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing in the game calls it; it came with
   the library.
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
