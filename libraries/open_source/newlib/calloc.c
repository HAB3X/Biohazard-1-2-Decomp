// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > calloc.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/calloc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define _calloc_r _memalign_r
#include "libc/newlib_reent.h"
#include "libc/newlib_mallocr.h"


// src: DW4 src/newlib/calloc.c calloc
void *calloc(unsigned int n, unsigned int size) __asm__("memalign");

/* Gets a block of memory for `n` items of `size` bytes each, filled with zeros (the C library's calloc). The memory
   pool is locked for the duration, so two jobs cannot change it at once. Out: the block, or 0 when there is no memory.
   Games: Both games; File 2 also has its own copy in 001915C8_1_f2.c.
   Versions: Japanese. */
void *calloc(unsigned int n, unsigned int size) {
    void *result;

    __malloc_lock(_REENT);
    result = _calloc_r(_REENT, n, size);
    __malloc_unlock(_REENT);
    return result;
}
