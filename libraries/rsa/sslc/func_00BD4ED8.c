// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD4ED8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   des_check_parity: true when every key byte has odd parity.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4ED8.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern const unsigned char odd_parity[256];

/* Checks that every byte of a DES key has an odd number of 1 bits. Out: 1 when so.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by des_set_key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD4ED8.c func_00BD4ED8
int des_check_parity(des_cblock *key) {
    int i;
    for (i = 0; i < (sizeof(des_cblock)); i++) {
        if ((*key)[i] != odd_parity[(*key)[i]]) {
            return 0;
        }
    }

    return 1;
}
