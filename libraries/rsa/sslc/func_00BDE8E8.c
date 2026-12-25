// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDE8E8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_get_ext: the extension at an index, or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE8E8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Gives the certificate extra at a given place. Out: the extra, or nothing for a bad place.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link, but nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDE8E8.c func_00BDE8E8
X509_EXTENSION *X509v3_get_ext(STACK *x, int loc) {
    if (((x == 0) || (x->num <= loc)) || (loc < 0)) {
        return (void *)0;
    } else {
        return (X509_EXTENSION *)x->data[loc];
    }
}
