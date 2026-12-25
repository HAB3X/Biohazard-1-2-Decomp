// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBA4D8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_PKEY_cmp_parameters: 0 when two DSA keys share their parameters, 1 when they differ, -1 for other key types.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA4D8.c.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int BN_cmp(BIGNUM *a, BIGNUM *b);

/* Compares the shared numbers of two DSA keys. Out: 0 when the same, 1 when different, -1 when the keys are not both
   DSA.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by SSL_EVP_PKEY_cmp_parameters.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA4D8.c func_00BBA4D8
int EVP_PKEY_cmp_parameters(EVP_PKEY *a, EVP_PKEY *b) {
    if ((a->type == 116) && (b->type == 116)) {
        if ((BN_cmp(a->pkey.dsa->p, b->pkey.dsa->p) || BN_cmp(a->pkey.dsa->q, b->pkey.dsa->q)) ||
            BN_cmp(a->pkey.dsa->g, b->pkey.dsa->g)) {
            return 1;
        }
        return 0;
    }
    return -1;
}
