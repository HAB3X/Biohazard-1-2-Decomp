// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC7270.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSLv23_client_method: the version-negotiating client method, built from the base method on first use.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7270.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/client_method.h"

extern void *memcpy(void *, const void *, unsigned int);

extern int D_007189A0;

extern PalClientMethod D_00720740;

extern const PalClientMethod *sslv23_base_method(void);

extern struct ssl_st;

extern int ssl23_connect(struct ssl_st *);

extern SSL_METHOD *ssl23_get_client_method(int version);

/* Gives the function table a connection uses to speak whichever version the server accepts (it opens in a form both
   old and new servers understand). The table is filled in on first use.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by https_init_common.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC7270.c func_00BC7270
SSL_METHOD *SSLv23_client_method(void) {
    if (D_007189A0) {
        D_007189A0 = 0;
        memcpy((char *)&D_00720740, (char *)sslv23_base_method(), sizeof(PalClientMethod));
        D_00720740.base.ssl_connect = ssl23_connect;
        D_00720740.base.get_ssl_method = ssl23_get_client_method;
    }
    return &D_00720740.base;
}
