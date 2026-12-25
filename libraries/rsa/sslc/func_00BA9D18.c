// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA9D18.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   mem_free: the memory BIO's destructor.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9D18.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void BUF_MEM_free(BUF_MEM *a);

/* Frees a memory channel's memory area when the channel's free-on-close setting is on (it is unless the area was
   handed in by the caller). Out: 1; 0 for no channel.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses for its online login pages; nothing shows on screen.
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
