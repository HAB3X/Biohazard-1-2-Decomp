// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD87D8_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_SESSION_get_ex_data: reads a value from a session's extra data (offset 0xbc).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD87D8.c.
   Words: session: the keys agreed with one server, kept so the next link can reuse them; extra data (ex_data): numbered
   places where the program using the library can hang its own values on a record. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern s32 CRYPTO_get_ex_data(void *, s32, s8 *);

/* Reads a value from an extra-data slot of a session.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing in the game calls it; it came with the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD87D8.c func_00BD87D8
s32 SSL_SESSION_get_ex_data(s32 session, s32 index, s8 *value) {
    /* The session's extra data is kept at byte 0xBC of its record. */
    return CRYPTO_get_ex_data((session + 0xBC), index, value);
}
