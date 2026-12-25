// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBA788.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   EVP_PKEY_free: drops one reference and frees the key with the last.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA788.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

M2C_UNK EVP_PKEY_free_it(s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(s32);

extern char D_0071D260[];

/* Lets go of a key record: counts one user out (with the library's lock held) and frees the key and the record when
   nobody is left.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by SSL_EVP_PKEY_free, d2i_PrivateKey
   and 5 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA788.c func_00BBA788
void EVP_PKEY_free(s32 key) {
    if (key != 0) {
        if (R_locked_add(key + 8, -1, 0xA, ((void *)D_0071D260), 0xF2) <= 0) {
            EVP_PKEY_free_it(key);
            R_free(key);
        }
    }
}
