// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD9C70.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   sk_delete: removes and returns the pointer at an index.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9C70.c.
   Words: stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Takes the entry at a given place out of a list and closes the gap. Out: the entry, or 0 for a bad place.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by sk_delete_ptr, sk_shift and 3
   more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD9C70.c func_00BD9C70
char *sk_delete(STACK *stack, int index) {
    char *item;
    int i, last;
    if (stack->num == 0 || index < 0 || index >= stack->num) {
        return 0;
    }
    item = stack->data[index];
    if (index != stack->num - 1) {
        last = stack->num - 1;
        for (i = index; i < last; i++) {
            stack->data[i] = stack->data[i + 1];
        }
    }
    stack->num--;
    return item;
}
