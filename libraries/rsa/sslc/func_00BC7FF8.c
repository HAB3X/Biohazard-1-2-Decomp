// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC7FF8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl23_write: while the connection is still negotiating, completes the handshake and then writes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7FF8.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions; error report a/b/c: a note kept in a list for
   a developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more is
   one passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

extern int *__errno(void);

typedef struct ssl_st SSL;

extern struct ssl_st {
    unsigned char reserved_00[28];
    int in_handshake;
    int (*handshake_func)();
    unsigned char reserved_24[204];
};

extern int SSL_write(SSL *ssl, const char *buf, int num);

extern int SSL_state(SSL *ssl);

extern int ssl_undefined_function(SSL *s);

/* Writes through a connection whose version is not yet settled: finishes the opening exchange first, then writes
   with the version agreed. Out: the bytes written, or -1.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing calls it by name; it sits in a table of functions (in
   sslc_extra_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC7FF8.c func_00BC7FF8
int ssl23_write(SSL *s, const char *buf, int len) {
    int n;
    *__errno() = 0;
    if ((SSL_state(s) & (0x1000 | 0x2000)) && (!s->in_handshake)) {
        if (!s->handshake_func) {
            /* Error report 20/121/1101 (SSL): the link was not told whether it is the client or the server. */
            ERR_put_error(20, 121, 1101, 0, 0);
            return -1;
        }
        n = s->handshake_func(s);
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            /* Error report 20/121/229 (SSL): the handshake failed. */
            ERR_put_error(20, 121, 229, 0, 0);
            return -1;
        }
        return SSL_write(s, buf, len);
    } else {
        ssl_undefined_function(s);
        return -1;
    }
}
