// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCEE70.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_do_handshake: runs the handshake when one is pending, checking for renegotiation first.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCEE70.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions; error report a/b/c: a note kept in a list for
   a developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more is
   one passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct ssl_st SSL;

typedef struct ssl_method_st {
    unsigned char reserved_00[44];
    int (*ssl_renegotiate_check)(SSL *s);
    unsigned char reserved_30[44];
} SSL_METHOD;

extern struct ssl_st {
    unsigned char reserved_00[8];
    SSL_METHOD *method;
    unsigned char reserved_0c[20];
    int (*handshake_func)();
    unsigned char reserved_24[204];
};

extern int SSL_state(SSL *ssl);

/* Runs the opening exchange of a secure connection when one is due. Out: 1 when done; 0 or less when it failed or
   needs more data; -1 with an error noted when the side (client or server) was never set.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by sceHTTPSOpen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCEE70.c func_00BCEE70
int SSL_do_handshake(SSL *s) {
    int ret = 1;
    if (s->handshake_func == ((void *)0)) {
        /* Error report 20/180/144 (SSL): the link was not told whether it is the client or the server. */
        ERR_put_error(20, 180, 144, (void *)0, 0);
        return -1;
    }
    s->method->ssl_renegotiate_check(s);
    if ((SSL_state(s) & (0x1000 | 0x2000)) || (SSL_state(s) & 0x4000)) {
        ret = s->handshake_func(s);
    }
    return ret;
}
