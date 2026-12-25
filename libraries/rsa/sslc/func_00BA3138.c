// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA3138.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_pop.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3138.c.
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

/* Takes a channel out of its chain, joining its neighbours, then tells it with command 7 ("you were taken out"). Out:
   the channel that came after it.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA3138.c func_00BA3138
BIO *BIO_pop(BIO *b) {
    BIO *ret;
    if (b == 0) {
        return (void *)0;
    }
    ret = b->next_bio;
    if (b->prev_bio != 0) {
        b->prev_bio->next_bio = b->next_bio;
    }
    if (b->next_bio != 0) {
        b->next_bio->prev_bio = b->prev_bio;
    }
    b->next_bio = (void *)0;
    b->prev_bio = (void *)0;
    BIO_ctrl(b, 7, 0, (void *)0);
    return ret;
}
