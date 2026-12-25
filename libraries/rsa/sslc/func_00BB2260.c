// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB2260.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2260.c.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line; error report a/b/c: a note kept in a list for a developer (no player sees
   it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another
   part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/common_global.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);

/* Frees a DSA key record. DSA's functions are installed in the library's shared settings so that a build can leave
   DSA out; this one calls the installed function. With none installed it only notes an error.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by d2i_DSAparams, d2i_DSAPrivateKey
   and 2 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB2260.c func_00BB2260
void DSA_free(s32 dsa) {
    M2C_UNK (*method)(s32);

    method = get_common_global()->dsa_free;
    if (method == NULL) {
        /* Error report 10/103/14 (DSA keys): not supported in this build. */
        ERR_put_error(0xA, 0x67, 0xE, 0, 0);
        return;
    }
    method(dsa);
}
