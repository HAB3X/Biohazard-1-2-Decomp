// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC7210.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl23_get_client_method: the client method for a negotiated protocol version: SSL 2, SSL 3 or TLS 1.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7210.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern SSL_METHOD *SSLv2_client_method(void);

extern SSL_METHOD *SSLv3_client_method(void);

extern SSL_METHOD *TLSv1_client_method(void);

/* Gives the function table a connection uses to speak a given protocol version as the client, from the "any version"
   table: 2 for SSL 2, 0x300 for SSL 3, 0x301 for TLS 1. Out: the table, or nothing.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing calls it by name; it sits in a table of functions (in
   func_00BC7270.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC7210.c func_00BC7210
SSL_METHOD *ssl23_get_client_method(int ver) {
    if (ver == 0x0002) {
        return SSLv2_client_method();
    } else if (ver == 0x0300) {
        return SSLv3_client_method();
    } else if (ver == 0x0301) {
        return TLSv1_client_method();
    } else {
        return (void *)0;
    }
}
