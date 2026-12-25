// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA9D18.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   mem_free: the memory BIO's destructor.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9D18.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void BUF_MEM_free(BUF_MEM *a);

/* Frees a memory channel's memory area, when the channel was told to. Out: 1; 0 for no channel.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA9D18.c func_00BA9D18
int mem_free(BIO *a) {
    if (a == 0) {
        return 0;
    }
    if (a->shutdown) {
        if (a->init && (a->ptr != 0)) {
            BUF_MEM_free((BUF_MEM *)a->ptr);
            a->ptr = (void *)0;
        }
    }
    return 1;
}
