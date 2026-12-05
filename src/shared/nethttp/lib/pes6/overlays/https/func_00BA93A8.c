// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: library code: file_write.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA93A8.c. */

#include "pes6/https/ssleay_091b_types.h"

extern size_t Libc_Fwrite(const void *, size_t _size, size_t _n, FILE *);

// src: PES6 src/overlays/https/func_00BA93A8.c func_00BA93A8
int file_write(BIO *b, char *in, int inl) {
    int ret = 0;
    if (b->init && (in != 0)) {
        if (Libc_Fwrite(in, (int)inl, 1, (FILE *)b->ptr)) {
            ret = inl;
        }
    }
    return ret;
}
