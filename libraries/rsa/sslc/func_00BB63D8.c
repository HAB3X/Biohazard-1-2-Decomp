// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB63D8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   lh_doall_arg: calls func(item, arg) on every stored item, last bucket first.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB63D8.c.
   Words: LHASH: SSL-C's hash table, which grows and shrinks as entries come and go. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Calls a function on every entry of a look-up table, with one extra value.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by SSL_SESSION_new.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB63D8.c func_00BB63D8
void lh_doall_arg(LHASH *lh, void (*func)(), char *arg) {
    int i;
    LHASH_NODE *a;
    LHASH_NODE *n;
    for (i = lh->num_nodes - 1; i >= 0; i--) {
        a = lh->b[i];
        while (a != 0) {
            n = a->next;
            func(a->data, arg);
            a = n;
        }
    }
}
