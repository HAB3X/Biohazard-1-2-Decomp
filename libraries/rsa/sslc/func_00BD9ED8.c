// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD9ED8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   sk_shift: removes the first item.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9ED8.c.
   Words: stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern char *sk_delete(STACK *st, int loc);

/* Takes the first entry off a list. Out: the entry, or nothing for an empty list.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Nothing in the game calls it; it came with
   the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD9ED8.c func_00BD9ED8
char *sk_shift(STACK *st) {
    if (st == 0) {
        return (void *)0;
    }
    if (st->num <= 0) {
        return (void *)0;
    }
    return sk_delete(st, 0);
}
