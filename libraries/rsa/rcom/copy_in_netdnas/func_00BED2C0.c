// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BED2C0.c */
/* netdnas: takes a memory block from a pool and copies data into it. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Takes a block of memory of the given size in bytes, puts it on a memory pool's list (so it is given back when the
   pool is freed), and copies the given data into it. Out: 0, or an error number when memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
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
