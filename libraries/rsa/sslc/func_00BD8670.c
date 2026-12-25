// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD8670.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_CIPHER_get_version: the protocol family of a cipher, from the top byte of its identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8670.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); SSL, TLS, handshake: the agreed
   way two computers set up a scrambled link; the opening exchange of keys and certificates is the handshake. SSL 2, SSL
   3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern char D_0071F540[];

extern char D_0071F548[];

extern char D_0071F308[];

extern char D_0071F4B0[];

/* Gives the name of the protocol version a cipher choice belongs to: "TLSv1/SSLv3", "SSLv2", "unknown", or "(NONE)"
   for no choice.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing in the game calls it; it came with the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD8670.c func_00BD8670
char *SSL_CIPHER_get_version(SSL_CIPHER *c) {
    int i;
    if (c == ((void *)0)) {
        return D_0071F540 /* "(NONE)" */;
    }
    i = (int)(c->id >> 24L);
    if (i == 3) {
        return D_0071F548 /* "TLSv1/SSLv3" */;
    } else if (i == 2) {
        return D_0071F308 /* "SSLv2" */;
    } else {
        return D_0071F4B0 /* "unknown" */;
    }
}
