// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC8218.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl2_get_client_method: the SSL 2 client method for version 2.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC8218.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern s32 SSLv2_client_method(void);

/* Gives the SSL 2 client table for version 2, nothing for other versions.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing calls it by name; it sits in a table of functions (in
   func_00BC7270_1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC8218.c func_00BC8218
s32 ssl2_get_client_method(s32 version) {
    if (version == 2) {
        return SSLv2_client_method();
    }
    return 0;
}
