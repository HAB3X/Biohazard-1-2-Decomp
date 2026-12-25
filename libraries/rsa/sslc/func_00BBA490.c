// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBA490.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_PKEY_missing_parameters: true for a DSA key without all of p, q and g.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA490.c.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Says whether a DSA key lacks any of its three shared numbers. Out: 1 when some are missing, 0 when not (or for
   another kind of key).
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by EVP_PKEY_copy_parameters,
   X509_get_pubkey_parameters and 1 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA490.c func_00BBA490
int EVP_PKEY_missing_parameters(EVP_PKEY *pkey) {
    if (pkey->type == 116) {
        DSA *dsa;
        dsa = pkey->pkey.dsa;
        if (((dsa->p == 0) || (dsa->q == 0)) || (dsa->g == 0)) {
            return 1;
        }
    }
    return 0;
}
