// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA588.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BUF_MEM_free: wipes and frees a buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA588.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

extern void *memset(void *, int, size_t);

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

/* Wipes a growing memory area's memory to zeros (so no secret is left), frees it, then frees the area's record.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA588.c func_00BAA588
void BUF_MEM_free(BUF_MEM *a) {
    if (a == 0) {
        return;
    }
    if (a->data != 0) {
        memset(a->data, 0, (unsigned int)a->max);
        R_free(a->data);
    }
    R_free(a);
}
