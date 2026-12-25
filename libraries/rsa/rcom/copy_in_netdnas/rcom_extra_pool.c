// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra_pool.c */
/* netdnas: finding a block in a memory pool, from RSA's scrambling library (the code is the library's own, as open-bn
   has it). A memory pool is the list of memory blocks one job takes, so all of them can be given back together. The
   words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define B_MemoryPoolFindAllocedObject func_00724328

#include "rcom/bsafe.h"


/* Looks through a memory pool's list for the entry of a given block of memory. Out: the entry, or 0 when the pool does
   not have the block (or no block is given).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolFindAllocedObject
BsafePoolEntry *B_MemoryPoolFindAllocedObject(BsafeMemoryPool *pool, void *dataPtr)
{
    unsigned int i;
    BsafePoolEntry *entry;

    if (dataPtr == 0)
        return 0;
    i = pool->count;
    entry = pool->entries;
    while (i-- > 0) {
        if (entry->dataPtr == dataPtr)
            return entry;
        entry++;
    }
    return 0;
}
