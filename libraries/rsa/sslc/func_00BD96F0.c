// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD96F0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_EVP_PKEY_save_parameters: EVP_PKEY_save_parameters when DSA is enabled, else 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD96F0.c.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

s32 EVP_PKEY_save_parameters(s32, s32);

s32 SSL_feature_test(M2C_UNK);

/* Sets whether a DSA key writes its shared numbers out with its public key, when DSA is switched on. Out: the
   earlier setting; 0 when DSA is off.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing in the game calls it; it came with the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD96F0.c func_00BD96F0
s32 SSL_EVP_PKEY_save_parameters(s32 key, s32 mode) {
    if (SSL_feature_test(2) != 0) {
        return EVP_PKEY_save_parameters(key, mode);
    }
    return 0;
}
