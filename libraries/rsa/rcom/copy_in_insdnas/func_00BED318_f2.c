// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BED318_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copy of RSA's B_MemoryPoolAdoptData (bsafe_mempool.c has the
   library's and explains pools). The DNAS check (Sony's disc and network check, run before File 2 goes online) uses
   the library to scramble, unscramble and check its data; the player sees only the check's progress. File 2's copy
   of netdnas's code; the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag).
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006BCE40(BsafeMemoryPool *pool, void *data, u32 size,
                         void (*destructor)(void *)); /* B_MemoryPoolAdoptHelper, held by netdnas's copy */
extern void func_006C8E58(void *p); /* T_free, held by netdnas's copy */

/* Puts an existing block of memory under a pool's care, with no clean-up function. If the pool's list cannot grow,
   the block is wiped with zeros, freed, and the caller's pointer cleared here. Out: 0, or BE_ALLOC. Runs during the
   DNAS check, whenever the library takes memory through a pool. Probably RSA's B_MemoryPoolAdoptData: netdnas's copy
   has that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BED318.c func_00BED318
s32 func_006BCDD8(BsafeMemoryPool *pool, void **data, u32 size) {
    s32 status = func_006BCE40(pool, *data, size, 0);

    if (!status) {
        return 0;
    }
    T_memset(*data, 0, size);
    func_006C8E58(*data);
    *data = 0;
    return status;
}
