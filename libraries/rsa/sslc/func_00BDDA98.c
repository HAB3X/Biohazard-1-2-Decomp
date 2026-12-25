// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDDA98.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_STORE_CTX_new: allocates a store context without clearing it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDA98.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function,
   c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number). Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);

s32 R_malloc(M2C_UNK);

/* Gets the memory (0x34, 52 bytes, not cleared) for a working record for checking one chain of certificates. Out: the
   record, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BAB748.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDDA98.c func_00BDDA98
s32 X509_STORE_CTX_new(void) {
    s32 context;

    context = R_malloc(0x34);
    if (context == 0) {
        /* Error report 11/234/33 (certificates): out of memory. */
        ERR_put_error(0xB, 0xEA, 0x21, 0, 0);
    }
    return context;
}
