// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD9F08.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   sk_pop: removes the last item.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9F08.c.
   Words: stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern char *sk_delete(STACK *st, int loc);

/* Takes the last entry off a list. Out: the entry, or nothing for an empty list.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by d2i_X509_NAME, R_lockids_free and
   4 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD9F08.c func_00BD9F08
char *sk_pop(STACK *st) {
    if (st == 0) {
        return (void *)0;
    }
    if (st->num <= 0) {
        return (void *)0;
    }
    return sk_delete(st, st->num - 1);
}
