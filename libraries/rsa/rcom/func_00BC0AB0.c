// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0AB0.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0AB0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

/* Gives back a block of memory, when there is one, and takes a new one of the given size in bytes; the old contents are
   not kept. Out: the new block, or nothing when memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0AB0.c func_00BC0AB0
char *R_remalloc(char *a, int n) {
    if (a != 0) {
        R_free((char *)a);
    }
    a = (char *)R_malloc(n);
    return a;
}
