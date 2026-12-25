// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB22B8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB22B8.c.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line; error report a/b/c: a note kept in a list for a developer (no player sees
   it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another
   part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/common_global.h"

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Copies a DSA key's three shared numbers into a new record. DSA's functions are installed in the library's shared
   settings so that a build can leave DSA out; this one calls the installed function. Out: the copy, or 0 with an
   error noted when none is installed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing in the game calls it; it came with
   the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB22B8.c func_00BB22B8
s32 DSA_params_dup(s32 dsa) {
    s32 (*method)(s32);

    method = get_common_global()->dsa_params_dup;
    if (method == NULL) {
        /* Error report 10/109/14 (DSA keys): not supported in this build. */
        ERR_put_error(0xA, 0x6D, 0xE, 0, 0);
        return 0;
    }
    return method(dsa);
}
