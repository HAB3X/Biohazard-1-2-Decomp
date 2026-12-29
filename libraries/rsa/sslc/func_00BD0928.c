// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD0928.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD0928.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   BIO: SSL-C's stand-in for a file or a network line, so code reads and writes without caring which; callback: a
   function handed over to be run later, when something happens; digest: a fingerprint, a short number worked out from
   data (MD2, MD5 and SHA-1 are three ways); cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three);
   RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides
   agree a shared key over an open line; SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the
   opening exchange of keys and certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions; session: the
   keys agreed with one server, kept so the next link can reuse them; reference count: how many parts of the program
   still use a record; it is freed when that reaches 0; stack (sk_): SSL-C's growable list of pointers; LHASH: SSL-C's
   hash table, which grows and shrinks as entries come and go; object number (NID): SSL-C's own number for one standard
   name, such as an algorithm or a certificate field; extra data (ex_data): numbered places where the program using the
   library can hang its own values on a record. Other words: libraries/README.md. */

#include <stdio.h>
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"

/* SSL 2: sends what is left of the message being built. Out: 1 when all of it went, -1 on an error, 0 when more is
   left.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by client_finished. */
// src: PES6 src/overlays/https/func_00BD0928.c func_00BD0928
int ssl2_do_write(SSL *s) {
    int ret;
    ret = ssl2_write(s, &s->init_buf->data[s->init_off], s->init_num);
    if (ret == s->init_num) {
        return 1;
    }
    if (ret < 0) {
        return -1;
    }
    s->init_off += ret;
    s->init_num -= ret;
    return 0;
}
