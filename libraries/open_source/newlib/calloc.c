// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > calloc.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/calloc.c.
   The function below compiles to the same bytes as Outbreak's. DW4's file is calloc.c, but the game's symbol lists
   and its code (it calls _memalign_r) show this function is memalign.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libc/newlib_reent.h"
#include "libc/newlib_mallocr.h"

void *_memalign_r(struct _reent *reent, unsigned int align, unsigned int size);

/* The C library's memalign: gets a block of heap memory (memory handed out as the game asks for it) that starts at a
   multiple of `align` bytes. The heap is locked while _memalign_r does the work. In: `align`; `size`, in bytes.
   Out: the block, or 0 when there is no room. No C function of ours calls it.
   Name: the C library's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/calloc.c calloc (the same bytes as this function, under the donor's name)
void *memalign(unsigned int align, unsigned int size) {
    void *result;

    __malloc_lock(_REENT);                            /* lock the heap: no other job may change it meanwhile */
    result = _memalign_r(_REENT, align, size);
    __malloc_unlock(_REENT);
    return result;
}
