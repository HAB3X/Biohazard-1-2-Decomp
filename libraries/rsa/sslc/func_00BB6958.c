// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB6958.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   MD2_Init: clears an MD2 context.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6958.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void *memset(void *, int, size_t);

/* Starts an MD2 fingerprint sum.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB6958.c func_00BB6958
void MD2_Init(MD2_CTX *c) {
    c->num = 0;
    memset(c->state, 0, 16 * (sizeof(unsigned int)));
    memset(c->cksm, 0, 16 * (sizeof(unsigned int)));
    memset(c->data, 0, 16);
}
