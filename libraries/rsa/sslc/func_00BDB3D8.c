// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDB3D8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   tls1_clear: clears SSL 3 connection state and sets the TLS 1 version.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDB3D8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssl_records.h"

extern void ssl3_clear(SSL *s);

/* Resets a connection's state for a new TLS 1 connection.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDB3D8.c func_00BDB3D8
void tls1_clear(SSL *s) {
    ssl3_clear(s);
    s->version = 0x0301;
}
