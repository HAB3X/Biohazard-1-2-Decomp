// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDDA58_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_STORE_CTX_get_ex_data: reads a value from a store context's extra data (offset 0x2c).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDA58.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   extra data (ex_data): numbered places where the program using the library can hang its own values on a record. Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern s32 CRYPTO_get_ex_data(void *, s32, s8 *);

/* Reads a value from an extra-data slot of a chain-checking record.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BAB748.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDDA58.c func_00BDDA58
s32 X509_STORE_CTX_get_ex_data(s32 context, s32 index, s8 *value) {
    /* The working record's extra data is kept at byte 0x2C of it. */
    return CRYPTO_get_ex_data((context + 0x2C), index, value);
}
