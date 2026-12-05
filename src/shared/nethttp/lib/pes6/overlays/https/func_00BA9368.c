// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: library code: file_read.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9368.c. */

#include "pes6/https/ssleay_091b_types.h"

extern size_t fread(void *, size_t _size, size_t _n, FILE *);

// src: PES6 src/overlays/https/func_00BA9368.c func_00BA9368
int file_read(BIO *b, char *out, int outl) {
    int ret = 0;
    if (b->init && (out != 0)) {
        ret = fread(out, 1, (int)outl, (FILE *)b->ptr);
    }
    return ret;
}
