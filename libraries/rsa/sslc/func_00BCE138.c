// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCE138.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl_cipher_ptr_id_cmp: the same ordering for a stack of cipher pointers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE138.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); stack (sk_): SSL-C's growable list
   of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Compares two cipher choices by identity number, for sorting a list of them.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing calls it by name; it sits in a table of functions (in
   s2_clnt_get_server_hello.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCE138.c func_00BCE138
int ssl_cipher_ptr_id_cmp(SSL_CIPHER **ap, SSL_CIPHER **bp) {
    long l;
    l = (*ap)->id - (*bp)->id;
    if (l == 0L) {
        return 0;
    } else {
        return (l > 0) ? (1) : (-1);
    }
}
