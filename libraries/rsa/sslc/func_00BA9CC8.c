// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA9CC8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   mem_new: the memory BIO's constructor, with an owned buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9CC8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern BUF_MEM *BUF_MEM_new(void);

/* Sets a new memory channel up with an empty growing memory area. Out: 1, or 0 when memory runs out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA9CC8.c func_00BA9CC8
int mem_new(BIO *bi) {
    BUF_MEM *b;
    if ((b = BUF_MEM_new()) == 0) {
        return 0;
    }
    bi->shutdown = 1;
    bi->init = 1;
    bi->num = -1;
    bi->ptr = (char *)b;
    return 1;
}
