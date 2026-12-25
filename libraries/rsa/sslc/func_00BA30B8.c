// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA30B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_push.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA30B8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - control function, command: the one function of a channel or look-up that takes every other request, picked by a
     command number.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern long BIO_ctrl(BIO *b, int cmd, long larg, char *parg);

/* Joins a channel onto the end of a chain of channels, so data flows through one into the next, then tells the first
   channel with command 6 ("a channel was joined on"). Out: the first channel of the chain.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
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
