// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCDD40.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_write: writes through the protocol's method; fails once a shutdown has been sent.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDD40.c.
   Words: error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the
   function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number).
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct ssl_method_st {
    unsigned char reserved_00[32];
    int (*ssl_write)();
    unsigned char reserved_24[52];
} SSL_METHOD;

typedef struct ssl_st {
    unsigned char reserved_00[8];
    SSL_METHOD *method;
    unsigned char reserved_0c[12];
    int rwstate;
    unsigned char reserved_1c[16];
    int shutdown;
    unsigned char reserved_30[152];
} SSL;

/* Writes application data to a secure connection, through its version's function. Out: the bytes written; -1 with an
   error noted when this side has already closed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by ssl23_write and sceHTTPSSend.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCDD40.c func_00BCDD40
int SSL_write(SSL *s, char *buf, int num) {
    if (s->shutdown & 1) {
        s->rwstate = 1;
        /* Error report 20/209/207 (SSL): the link is already shut down. */
        ERR_put_error(20, 209, 207, (void *)0, 0);
        return -1;
    }
    return s->method->ssl_write(s, buf, num);
}
