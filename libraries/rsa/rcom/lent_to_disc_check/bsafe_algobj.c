// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_algobj.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_algobj.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_algobj.c
/*
 * The algorithm object of BSAFE: constructor, destructor, type checks, SetInfo and GetInfo.
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"


/* Sets an algorithm record to empty: no settings, no error, no algorithm, no marks.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void B_AlgorithmConstructor(BsafeAlgorithmObj *obj)
{
    B_InfoCacheConstructor(&obj->cache);
    B_ExtendedErrorConstructor(&obj->extError);
    T_memset(&obj->sub, 0, 8);
}

/* Frees what an algorithm record holds: its error details, its algorithm, and its settings.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void B_AlgorithmDestructor(BsafeAlgorithmObj *obj)
{
    BsafeAlgSub *sub;
    B_ExtendedErrorDestructor(&obj->extError);
    sub = obj->sub;
    if (sub != 0) {
        sub->base.destroy(sub);
        T_free(obj->sub);
    }
    B_MemoryPoolDestructor(&obj->cache.pool);
}

/* Checks that an algorithm record has its algorithm set and that it is of the expected class (scrambler, random-number
   maker and so on). Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_AlgorithmCheckType(BsafeAlgorithmObj *obj, void *expectedTag)
{
    BsafeAlgSub *sub = obj->sub;
    if (sub != 0)
        return ((void *)sub->base.destroy == expectedTag) ? 0 : BE_ALG_OPERATION_UNKNOWN;
    return BE_ALGORITHM_NOT_SET;
}

/* Checks that an algorithm record has an algorithm of the expected class and has been started. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_AlgorithmCheckTypeAndInitFlag(BsafeAlgorithmObj *obj, void *expectedTag)
{
    int status = B_AlgorithmCheckType(obj, expectedTag);
    if (status != 0)
        return status;
    return (obj->flags & 1) ? 0 : BE_ALGORITHM_NOT_INITIALIZED;
}

/* Stores one setting in an algorithm record, then builds the record's algorithm when that kind of setting has a
   builder. Once any setting is stored, only three late kinds are accepted, each only when the record's marks allow it:
   a starting value, a speed-up table for one kind of key sum, and "change the starting value". Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_AlgorithmSetInfo(BsafeAlgorithmObj *obj, B_AlgorithmInfoType *typeId, void *info)
{
    B_AlgorithmInfoTypeVTable *vtbl;
    int status;
    (void)info;

    if (obj->cache.itemCount != 0) {
        int flags = obj->flags;
        if (flags & 2) {
            if (typeId == &AIT_CBC_IV8)
                goto directSet;
        }
        if (flags & 4) {
            if (typeId == &AIT_ECAcceleratorTable)
                goto directSet;
        }
        if (!(flags & 8) || typeId != &AIT_RESET_IV)
            return BE_ALGORITHM_ALREADY_SET;
    }
directSet:
    status = (*typeId->vTable->AddInfo)(typeId, obj);
    if (status != 0)
        return status;
    vtbl = typeId->vTable;
    {
        int (*newHandler)() = vtbl->NewHandler;
        if (newHandler != 0) {
            BsafeAlgSub *newSub = (BsafeAlgSub *)(*newHandler)(typeId, obj);
            obj->sub = newSub;
            if (newSub == 0)
                return BE_ALLOC;
        }
    }
    return 0;
}

/* Gives an algorithm record's settings of one kind: from those stored, or made on request and then kept. Out: 0, or an
   error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_AlgorithmGetInfo(BsafeAlgorithmObj *obj, void **info, B_AlgorithmInfoType *typeId)
{
    int status;
    B_AlgorithmInfoTypeVTable *vtbl;
    if (obj->cache.itemCount == 0)
        return BE_ALGORITHM_NOT_SET;
    status = B_InfoCacheFindInfo(&obj->cache, info, typeId);
    if (status == 0)
        return 0;
    vtbl = typeId->vTable;
    status = (*vtbl->MakeInfo)(typeId, info, obj);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(&obj->cache, typeId, *info);
}
