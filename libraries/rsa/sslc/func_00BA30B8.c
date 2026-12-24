// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA30B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_push.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA30B8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern long BIO_ctrl(BIO *b, int cmd, long larg, char *parg);

/* Joins a channel onto the end of a chain of channels, so data flows through one into the next. Out: the head of the
   chain.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA30B8.c func_00BA30B8
BIO *BIO_push(BIO *b, BIO *bio) {
    BIO *lb;
    if (b == 0) {
        return bio;
    }
    lb = b;
    while (lb->next_bio != 0) {
        lb = lb->next_bio;
    }

    lb->next_bio = bio;
    if (bio != 0) {
        bio->prev_bio = lb;
    }
    BIO_ctrl(b, 6, 0, (void *)0);
    return b;
}
