// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > sslc > func_00BB4628_2_f2.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4628.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "http/types_5.h"

/* Gives the scrambling method a working record uses.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called only from code not yet turned into C.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BB4628.c func_00BB4628
s32 EVP_CIPHER_CTX_cipher(s32 *arg0) {
    return *arg0;
}
