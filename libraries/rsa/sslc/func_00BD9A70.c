// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD9A70.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   sk_new: an empty stack with room for 40 pointers and an optional comparison.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9A70.c.
   Words: stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/stack.h"

typedef unsigned int size_t;

/* Makes an empty list with room for 40 entries and an optional comparing function for keeping it sorted. Out: the
   list, or nothing.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by X509_NAME_new, OBJ_NAME_new_index
   and 9 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD9A70.c func_00BD9A70
STACK *sk_new(int (*c)()) {
    STACK *ret;
    int i;
    if ((ret = (STACK *)R_malloc(sizeof(STACK))) == ((void *)0)) {
        goto err0;
    }
    if ((ret->data = (char **)R_malloc((sizeof(char *)) * 40)) == ((void *)0)) {
        goto err1;
    }
    for (i = 0; i < 40; i++) {
        ret->data[i] = (void *)0;
    }

    ret->comp = c;
    ret->num_alloc = 40;
    ret->num = 0;
    ret->sorted = 0;
    return ret;
err1:
    R_free((char *)((char *)ret));

err0:
    return (void *)0;
}
