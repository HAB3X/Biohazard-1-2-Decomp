// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD9C10.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sk_delete_ptr: removes the first occurrence of a pointer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9C10.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern char *sk_delete(STACK *st, int loc);

/* Takes a given entry out of a list. Out: the entry, or nothing when it is not in the list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD9C10.c func_00BD9C10
char *sk_delete_ptr(STACK *st, char *p) {
    int i;
    for (i = 0; i < st->num; i++) {
        if (st->data[i] == p) {
            return sk_delete(st, i);
        }
    }

    return (void *)0;
}
