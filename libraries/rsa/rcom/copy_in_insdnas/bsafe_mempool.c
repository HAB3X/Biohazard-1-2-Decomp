// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_mempool.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), memory pools. A pool
   remembers every block of memory taken through it, each with an optional clean-up function, so all of them can be
   wiped and freed together (keys must not be left in memory). The DNAS check (Sony's disc and network check, run
   before File 2 goes online) uses this library to scramble, unscramble and check its data; the player sees only the
   check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB
   Navigator). Words such as pool and pointer are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_mempool.c
/* This overlay's C already defines these under their address names. */
#define T_free func_006C8E58

#include "rcom/bsafe.h"

/* Sets up an empty memory pool: no blocks, no list. Runs during the DNAS check, when a record is made.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_MemoryPoolConstructor(BsafeMemoryPool *pool)
{
    T_memset(pool, 0, sizeof(BsafeMemoryPool));
}

/* Frees a pool's blocks and its list of them. Runs during the DNAS check, when a record is destroyed.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_MemoryPoolDestructor(BsafeMemoryPool *pool)
{
    B_MemoryPoolReset(pool);
    T_free(pool->entries);
}

/* Frees every block a pool holds: through the block's own clean-up function if it has one, otherwise wiped with
   zeros first. The list is then empty, but keeps its memory. Runs during the DNAS check, when a record's settings
   are thrown away.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_MemoryPoolReset(BsafeMemoryPool *pool)
{
    unsigned int i;
    BsafePoolEntry *entry;

    i = pool->count;
    entry = pool->entries;
    while (i-- > 0) {
        if (entry->dataPtr != 0) {
            if (entry->destructor != 0) {
                entry->destructor(entry->dataPtr);
            } else {
                T_memset(entry->dataPtr, 0, entry->size);
                T_free(entry->dataPtr);
            }
            entry->dataPtr = 0;
        }
        entry++;
    }
    pool->count = 0;
}

/* Takes a block of memory that the pool will own. Out: 0, or BE_ALLOC when memory runs out.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_r8c_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_MemoryPoolAlloc(BsafeMemoryPool *pool, void **outPtr, unsigned int size)
{
    void *p = T_malloc(size);
    *outPtr = p;
    if (p == 0)
        return BE_ALLOC;
    return B_MemoryPoolAdoptData(pool, outPtr, size);
}

/* Takes a block the pool will own and copies data into it. Out: 0, or BE_ALLOC.
   Not built into the game: INSDNAS uses its own copy, func_006BCD80, in func_00BED2C0_f2.c (this one's bytes
   differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_MemoryPoolAllocAndCopy(BsafeMemoryPool *pool, void **outPtr, const void *src, unsigned int size)
{
    int status = B_MemoryPoolAlloc(pool, outPtr, size);
    if (status != 0)
        return status;
    T_memcpy(*outPtr, src, size);
    return 0;
}

/* Puts an existing block under a pool's care, with no clean-up function. If the pool's list cannot grow, the block
   is wiped, freed and the caller's pointer cleared here. Out: 0, or BE_ALLOC.
   Not built into the game: INSDNAS uses its own copy, func_006BCDD8, in func_00BED318_f2.c (this one's bytes
   differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_MemoryPoolAdoptData(BsafeMemoryPool *pool, void **pData, unsigned int size)
{
    int status;

    status = B_MemoryPoolAdoptHelper(pool, *pData, size, 0);
    if (status != 0) {
        T_memset(*pData, 0, size);
        T_free(*pData);
        *pData = 0;
        return status;
    }
    return 0;
}

/* Adds a block and its clean-up function to a pool's list. The list grows ten places at a time. Out: 0, or BE_ALLOC
   when the list cannot grow.
   Not built into the game: INSDNAS uses its own copy, func_006BCE40, in func_00BED380_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_MemoryPoolAdoptHelper(BsafeMemoryPool *pool, void *data, unsigned int size, BsafeDestructorFn destructor)
{
    /* The list is full: make one with ten more places, copy the old entries across and free the old list. */
    if (pool->capacity < pool->count + 1) {
        unsigned int newCapacity = pool->count + 10;
        void *newBuf = T_malloc(newCapacity * sizeof(BsafePoolEntry));
        if (newBuf == 0)
            return BE_ALLOC;
        T_memcpy(newBuf, pool->entries, pool->count * sizeof(BsafePoolEntry));
        T_free(pool->entries);
        pool->entries = newBuf;
        pool->capacity = newCapacity;
    }
    pool->entries[pool->count].dataPtr = data;
    pool->entries[pool->count].size = size;
    pool->entries[pool->count].destructor = destructor;
    pool->count++;
    return 0;
}

/* Changes the size of a block in a pool; a block the pool does not own yet is taken into it. When memory runs out
   the old block is gone (the resize frees it) and the caller's pointer is 0, so the pool's entry is emptied too.
   Out: 0, or BE_ALLOC.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_r8c_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_MemoryPoolRealloc(BsafeMemoryPool *pool, void **pData, unsigned int newSize)
{
    /* Find the pool's entry for the block, then resize it. */
    BsafePoolEntry *entry = B_MemoryPoolFindAllocedObject(pool, *pData);
    void *newPtr = T_realloc(*pData, newSize);
    *pData = newPtr;
    /* Out of memory: empty the entry, so the pool does not free the block a second time. */
    if (newPtr == 0) {
        if (entry != 0)
            entry->dataPtr = 0;
        return BE_ALLOC;
    }
    /* A block the pool did not own: take it in now. Otherwise note its new place and size. */
    if (entry == 0)
        return B_MemoryPoolAdoptData(pool, pData, newSize);
    entry->dataPtr = newPtr;
    entry->size = newSize;
    return 0;
}

/* Frees one block of a pool, through its clean-up function or wiped with zeros first, and sets the caller's pointer
   to nothing. A block the pool does not own is not freed. Runs during the DNAS check, when a step lets go of a block
   early.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_MemoryPoolFree(BsafeMemoryPool *pool, void **pData)
{
    BsafePoolEntry *entry = B_MemoryPoolFindAllocedObject(pool, *pData);
    if (entry != 0) {
        if (entry->destructor != 0) {
            entry->destructor(entry->dataPtr);
        } else {
            T_memset(*pData, 0, entry->size);
            T_free(*pData);
        }
        entry->dataPtr = 0;
    }
    *pData = 0;
}

/* Finds a pool's entry for a block. Out: the entry, or 0 when the pool does not own it. Runs during the DNAS check,
   when a block is resized or freed.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
