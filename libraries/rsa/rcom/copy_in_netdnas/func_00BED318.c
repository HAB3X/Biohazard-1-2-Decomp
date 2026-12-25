// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BED318.c */
/* netdnas: hands a memory block to a pool. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Puts a block of memory the caller already has on a memory pool's list, so it is given back when the pool is freed.
   When the list cannot grow, the block is wiped to zeros and given back here, and the caller's note of it is cleared.
   Out: 0, or an error number when memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BED318.c func_00BED318
s32 B_MemoryPoolAdoptData(BsafeMemoryPool *pool, void **data, u32 size) {
    s32 status = B_MemoryPoolAdoptHelper(pool, *data, size, 0);

    if (!status) {
        return 0;
    }
    T_memset(*data, 0, size);
    T_free(*data);
    *data = 0;
    return status;
}
