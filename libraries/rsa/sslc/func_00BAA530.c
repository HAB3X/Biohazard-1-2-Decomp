// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA530.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BUF_MEM_new: allocates an empty growable buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA530.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

/* Makes an empty growing memory area (a record of the memory, its used length and its room, which grows as needed).
   Out: the area, or nothing with an error noted.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA530.c func_00BAA530
BUF_MEM *BUF_MEM_new() {
    BUF_MEM *ret;
    ret = (BUF_MEM *)R_malloc(sizeof(BUF_MEM));
    if (ret == ((void *)0)) {
        ERR_put_error(7, 101, 1 | 32, (void *)0, 0);
        return (void *)0;
    }
    ret->length = 0;
    ret->max = 0;
    ret->data = (void *)0;
    return ret;
}
