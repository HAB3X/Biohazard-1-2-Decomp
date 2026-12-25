// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BED2C0.c */
/* netdnas: allocates a block the pool owns and copies data into it.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Takes a block the pool will own and copies data into it. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BED2C0.c func_00BED2C0
s32 B_MemoryPoolAllocAndCopy(BsafeMemoryPool *pool, void **data, const void *source, u32 size) {
    s32 status = B_MemoryPoolAlloc(pool, data, size);

    if (status) {
        return status;
    }
    T_memcpy(*data, source, size);
    return 0;
}
