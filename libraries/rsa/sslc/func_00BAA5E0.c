// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA5E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BUF_MEM_grow: changes a buffer's length, zeroing reused space and reallocating with 16 spare bytes; returns the
   new length or 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA5E0.c.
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

extern void *R_realloc(void *__r, size_t __size, size_t oldSize);

extern void *memset(void *, int, size_t);

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

/* Sets the used length of a growing memory area to `len` bytes. Shrinking just lowers the length; growing within the
   room it has clears the new bytes; growing past it gets new memory with 16 bytes to spare. Out: the length, or 0
   with an error noted when memory runs out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA5E0.c func_00BAA5E0
int BUF_MEM_grow(BUF_MEM *str, int len) {
    char *ret;
    unsigned int n;
    if (str->length >= len) {
        str->length = len;
        return len;
    }
    if (str->max >= len) {
        memset(&str->data[str->length], 0, len - str->length);
        str->length = len;
        return len;
    }
    n = len + 16;
    if (str->data == ((void *)0)) {
        ret = (char *)R_malloc(n);
    } else {
        ret = (char *)R_realloc(str->data, n, str->max);
    }
    if (ret == ((void *)0)) {
        ERR_put_error(7, 100, 1 | 32, (void *)0, 0);
        len = 0;
    } else {
        str->data = ret;
        str->length = len;
        str->max = n;
    }
    return len;
}
