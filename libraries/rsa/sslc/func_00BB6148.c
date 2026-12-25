// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB6148.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   lh_free: frees the chain nodes, the buckets and the table; not the stored items.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6148.c.
   Words: LHASH: SSL-C's hash table, which grows and shrinks as entries come and go. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

/* Frees a look-up table and its links (not the entries themselves).
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by ERR_free_strings, ERR_remove_state
   and 4 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB6148.c func_00BB6148
void lh_free(LHASH *lh) {
    unsigned int i;
    LHASH_NODE *n;
    LHASH_NODE *nn;
    for (i = 0; i < lh->num_nodes; i++) {
        n = lh->b[i];
        while (n != 0) {
            nn = n->next;
            R_free((char *)n);
            n = nn;
        }
    }

    R_free((char *)((char *)lh->b));
    R_free((char *)((char *)lh));
}
