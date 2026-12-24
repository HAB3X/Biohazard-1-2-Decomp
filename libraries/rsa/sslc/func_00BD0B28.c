// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD0B28.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_get_client_method: the SSL 3 client method for version 3.0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD0B28.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern SSL_METHOD *SSLv3_client_method();

/* Gives the SSL 3 client table for version 0x300, nothing for other versions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD0B28.c func_00BD0B28
SSL_METHOD *ssl3_get_client_method(int ver) {
    if (ver == 0x0300) {
        return SSLv3_client_method();
    } else {
        return (void *)0;
    }
}
