// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCEF98.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_get_version: the protocol's name.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCEF98.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssl_records.h"

extern char D_0071E110[];

extern char D_0071E118[];

extern char D_0071E120[];

extern char D_0071E128[];

/* Gives the name of the version a connection speaks: "TLSv1", "SSLv3", "SSLv2" or "unknown".
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by ssl_info_cb.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCEF98.c func_00BCEF98
char *SSL_get_version(SSL *s) {
    if (s->version == 0x0301) {
        return D_0071E110 /* "TLSv1" */;
    } else if (s->version == 0x0300) {
        return D_0071E118 /* "SSLv3" */;
    } else if (s->version == 0x0002) {
        return D_0071E120 /* "SSLv2" */;
    } else {
        return D_0071E128 /* "unknown" */;
    }
}
