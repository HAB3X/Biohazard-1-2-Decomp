// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_r8c_f2.c */
/* insdnas: functions of the RSA RCOM library that the library list does not link. The bodies are the library's own;
   the #defines below stand for this overlay's names.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define B_MemoryPoolAdoptData func_006BCDD8

#include "rcom/bsafe.h"

extern char bsafe_alg_bsafeAlgObjTag[];

/* Checks that a pointer really is an algorithm record, by its mark and its pointer to itself. Out: 0, or an error.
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

/* Checks an optional random-number maker: none at all is allowed; one that is given must be a valid algorithm
   record. Out: 0, or an error.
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

/* Takes a block of memory that the pool will own. Out: 0, or an error when memory runs out.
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

/* Changes the size of a block in a pool; a block the pool does not own yet is adopted. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolRealloc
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
