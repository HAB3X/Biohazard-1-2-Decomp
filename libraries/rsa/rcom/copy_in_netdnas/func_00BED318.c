// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BED318.c */
/* netdnas: hands an allocated block to the pool; when that fails the block is cleared and freed.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Puts an existing block under a pool's care. If the pool's list cannot grow, the block is wiped and freed here.
   Out: 0, or an error.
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
