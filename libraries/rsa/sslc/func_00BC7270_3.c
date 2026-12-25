// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC7270_3.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   TLSv1_client_method: the TLS 1 client method, built from the base method on first use.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7270.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/client_method.h"

extern void *memcpy(void *, const void *, unsigned int);

extern int D_007199B8;

extern PalClientMethod D_00720910;

extern const PalClientMethod *tlsv1_base_method(void);

extern struct ssl_st;

extern int ssl3_connect(struct ssl_st *);

extern SSL_METHOD *tls1_get_client_method(int version);

/* Gives the function table a connection uses to speak TLS version 1 as the client. The table is filled in on first
   use.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by ssl23_get_client_method,
   tls1_get_client_method and 1 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC7270.c func_00BC7270
SSL_METHOD *TLSv1_client_method(void) {
    if (D_007199B8) {
        D_007199B8 = 0;
        memcpy((char *)&D_00720910, (char *)tlsv1_base_method(), sizeof(PalClientMethod));
        D_00720910.base.ssl_connect = ssl3_connect;
        D_00720910.base.get_ssl_method = tls1_get_client_method;
    }
    return &D_00720910.base;
}
