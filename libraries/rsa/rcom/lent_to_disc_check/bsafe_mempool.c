// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_mempool.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_mempool.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_mempool.c
/*
 * The memory pool of BSAFE (B_MemoryPool*): the blocks it owns, each with its destructor.
 */
#include "rcom/bsafe.h"

/* Sets up an empty memory pool. (A pool remembers every block taken through it, so all can be wiped and freed
   together.)
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bsafe_mempool.c
void B_MemoryPoolConstructor(BsafeMemoryPool *pool)
{
    T_memset(pool, 0, sizeof(BsafeMemoryPool));
}

/* Frees a pool's blocks and its list of them.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void B_MemoryPoolDestructor(BsafeMemoryPool *pool)
{
    B_MemoryPoolReset(pool);
    T_free(pool->entries);
}

/* Frees every block a pool holds: through the block's own clean-up function if it has one, otherwise wiped first.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Takes a block of memory that the pool will own. Out: 0, or an error when memory runs out.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_MemoryPoolAlloc(BsafeMemoryPool *pool, void **outPtr, unsigned int size)
{
    void *p = T_malloc(size);
    *outPtr = p;
    if (p == 0)
        return BE_ALLOC;
    return B_MemoryPoolAdoptData(pool, outPtr, size);
}

/* Takes a block the pool will own and copies data into it. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_MemoryPoolAllocAndCopy(BsafeMemoryPool *pool, void **outPtr, const void *src, unsigned int size)
{
    int status = B_MemoryPoolAlloc(pool, outPtr, size);
    if (status != 0)
        return status;
    T_memcpy(*outPtr, src, size);
    return 0;
}

/* Puts an existing block under a pool's care, with no clean-up function of its own. If the pool's list cannot grow, the
   block is wiped and freed here. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Adds a block and its clean-up function to a pool's list, which grows ten places at a time. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_MemoryPoolAdoptHelper(BsafeMemoryPool *pool, void *data, unsigned int size, BsafeDestructorFn destructor)
{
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
    {
        unsigned int cnt = pool->count;
        pool->entries[cnt].destructor = destructor;
        pool->count = cnt + 1;
    }
    return 0;
}

/* Changes the size of a block in a pool; a block the pool does not own yet is adopted. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_MemoryPoolRealloc(BsafeMemoryPool *pool, void **pData, unsigned int newSize)
{
    BsafePoolEntry *entry = B_MemoryPoolFindAllocedObject(pool, *pData);
    void *newPtr = T_realloc(*pData, newSize);
    *pData = newPtr;
    if (newPtr == 0) {
        if (entry != 0)
            entry->dataPtr = 0;
        return BE_ALLOC;
    }
    if (entry == 0)
        return B_MemoryPoolAdoptData(pool, pData, newSize);
    entry->dataPtr = newPtr;
    entry->size = newSize;
    return 0;
}

/* Frees one block of a pool and clears the caller's note of where it was. A block the pool does not own is left alone.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Finds a pool's entry for a block. Out: the entry, or 0 when the pool does not own it.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
