// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BED2C0_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copy of RSA's B_MemoryPoolAllocAndCopy (bsafe_mempool.c has
   the library's and explains pools). The DNAS check (Sony's disc and network check, run before File 2 goes online)
   uses the library to scramble, unscramble and check its data; the player sees only the check's progress. File 2's
   copy of netdnas's code; the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag).
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Takes a block of memory the pool will own and copies data into it. Out: 0, or BE_ALLOC when memory runs out. Runs
   during the DNAS check, when a record keeps its own copy of a setting. Probably RSA's B_MemoryPoolAllocAndCopy:
   netdnas's copy has that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BED2C0.c func_00BED2C0
s32 func_006BCD80(BsafeMemoryPool *pool, void **data, const void *source, u32 size) {
    s32 status = B_MemoryPoolAlloc(pool, data, size);

    if (status) {
        return status;
    }
    T_memcpy(*data, source, size);
    return 0;
}
