// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > ssl_clear.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_clear.c). SSL_clear and ssl_clear_internal: SSL_clear is a
   wrapper of ssl_clear_internal in SSL-C.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/objects/objects_2.h"
#include "ssl/crypto/lhash/lhash_2.h"
#include "ssl/ssl/ssl_locl_2.h"

/* Resets a secure connection so it can be used for a new connection. Out: 1, or 0 on failure.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl23_connect.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_clear.c SSL_clear
int SSL_clear(s)
SSL *s;
{
    return (ssl_clear_internal(s, 0));
}
