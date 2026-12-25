// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_r8c_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: functions of RSA's RCOM library that the library list does not link here:
   the game's own copies (the bodies are the library's own; the #define below stands for this program's address
   name). The DNAS check (Sony's disc and network check, run before File 2 goes online) uses them to scramble,
   unscramble and check its data; the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0
   source in open-bn (the published source of Sony's BB Navigator). Words such as algorithm record, pool and pointer
   are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#define B_MemoryPoolAdoptData func_006BCDD8

#include "rcom/bsafe.h"

extern char bsafe_alg_bsafeAlgObjTag[];

/* Checks that a pointer really leads to an algorithm record: the record's address of itself must be its own address,
   and its mark the library's (B_CreateAlgorithmObject stamps both). Out: 0, or BE_ALGORITHM_OBJ. Runs during the
   DNAS check, at the start of every scrambling step.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 AlgorithmWrapCheck
int AlgorithmWrapCheck(BsafeAlgorithmObj *obj)
{
    int status;
    if (obj != 0) {
        if (obj->selfCheck == obj) {
            if (obj->selfCheck->tag == &bsafe_alg_bsafeAlgObjTag) {
                status = 0;
                goto done;
            }
        }
    }
    status = BE_ALGORITHM_OBJ;
done:
    return status;
}

/* Checks an optional random-number maker: none at all is allowed; one that is given must be a real algorithm record.
   Out: 0, or BE_RANDOM_OBJ. Runs during the DNAS check, at each scrambling step that may add random filling.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 RandomAlgorithmCheck
int RandomAlgorithmCheck(BsafeAlgorithmObj *randomAlg)
{
    int status;
    if (randomAlg == 0)
        return 0;
    status = AlgorithmWrapCheck(randomAlg);
    return status == 0 ? 0 : BE_RANDOM_OBJ;
}

/* Takes a block of memory that the pool will own. Out: 0, or BE_ALLOC when memory runs out. Runs during the DNAS
   check, whenever a record stores a setting.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolAlloc
int B_MemoryPoolAlloc(BsafeMemoryPool *pool, void **outPtr, unsigned int size)
{
    void *p = T_malloc(size);
    *outPtr = p;
    if (p == 0)
        return BE_ALLOC;
    return B_MemoryPoolAdoptData(pool, outPtr, size);
}

/* Changes the size of a block in a pool; a block the pool does not own yet is taken into it. When memory runs out
   the old block is gone (the resize frees it) and the caller's pointer is 0, so the pool's entry is emptied too.
   Out: 0, or BE_ALLOC. Runs during the DNAS check, when a store of settings grows.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolRealloc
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
