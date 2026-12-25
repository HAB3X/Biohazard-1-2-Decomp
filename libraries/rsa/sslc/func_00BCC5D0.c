// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCC5D0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   set_dh: replaces a temporary DH slot with a copy of the parameters carrying a fresh key pair.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line; error report a/b/c: a note kept in a list for a developer (no player sees
   it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another
   part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef struct TemporaryKey TemporaryKey;

extern TemporaryKey *DH_params_dup(const TemporaryKey *source);

extern s32 DH_generate_key(TemporaryKey *key);

extern void DH_free(TemporaryKey *key);

extern void ERR_put_error(s32, s32, s32, const char *, s32);

/* Gives a slot its own copy of a Diffie-Hellman key with a freshly made secret; any key the slot held is freed. Out:
   1, or 0 with an error noted.
   @bug: when DH_generate_key fails, the duplicate made just before is not freed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCC5D0.c func_00BCC5D0
s32 set_dh(TemporaryKey **slot, const TemporaryKey *key) {
    TemporaryKey *copy = DH_params_dup(key);

    if (!copy || !DH_generate_key(copy)) {
        /* Error report 20/214/2053 (SSL): the DH keys code it called failed. */
        ERR_put_error(20, 214, 0x805, 0, 0);
        return 0;
    }
    if (*slot) {
        DH_free(*slot);
    }
    *slot = copy;
    return 1;
}
