// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BF4EF0.c */
/* netdnas: takes a memory block from a pool and copies data into it. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Takes a block of memory of the given size in bytes from a memory pool (the list of blocks a job takes, given back
   together at its end) and copies the given data into it. Out: 0, or the pool's error number when memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BF4EF0.c func_00BF4EF0
s32 U_MemPoolMallocAndCopy(MemPool *pool, u32 size, const void *source, void **out) {
    s32 status = U_MemPoolMalloc(pool, size, out);

    if (status) {
        return status;
    }
    T_memcpy(*out, source, size);
    return 0;
}
