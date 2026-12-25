// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BED380_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copy of RSA's B_MemoryPoolAdoptHelper (bsafe_mempool.c has
   the library's and explains pools). The DNAS check (Sony's disc and network check, run before File 2 goes online)
   uses the library to scramble, unscramble and check its data; the player sees only the check's progress. File 2's
   copy of netdnas's code; the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag).
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern void func_006C8E58(void *p); /* T_free, held by netdnas's copy */

/* Adds a block of memory and its clean-up function to a pool's list. The list grows ten places at a time: a full
   list is copied into a new one with ten more places and the old one freed. Out: 0, or BE_ALLOC when the list cannot
   grow. Runs during the DNAS check, whenever the library takes memory through a pool. Probably RSA's
   B_MemoryPoolAdoptHelper: netdnas's copy has that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BED380.c func_00BED380
s32 func_006BCE40(BsafeMemoryPool *pool, void *data, u32 size, void (*destructor)(void *)) {
    BsafePoolEntry *entries;
    u32 capacity;

    if (pool->capacity < pool->count + 1) {
        capacity = pool->count + 10;
        entries = T_malloc(capacity * sizeof(*entries));
        if (!entries) {
            return BE_ALLOC;
        }
        T_memcpy(entries, pool->entries, pool->count * sizeof(*entries));
        func_006C8E58(pool->entries);
        pool->entries = entries;
        pool->capacity = capacity;
    }
    pool->entries[pool->count].data = data;
    pool->entries[pool->count].size = size;
    pool->entries[pool->count++].destructor = destructor;
    return 0;
}
