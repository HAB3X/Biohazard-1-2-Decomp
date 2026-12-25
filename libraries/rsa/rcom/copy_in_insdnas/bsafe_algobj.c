// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_algobj.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the inside of an algorithm
   record: setting it up, freeing it, checking its kind, and storing and giving back its settings. The DNAS check
   (Sony's disc and network check, run before File 2 goes online) uses this library to scramble, unscramble and check
   its data; the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the
   published source of Sony's BB Navigator). Words such as algorithm record and descriptor are explained in
   libraries/README.md. An algorithm record's marks (flags): 1 started; 2 a starting value may still be given; 4 a
   speed-up table may still be given; 8 a chained scrambler is stored, so its starting value may be changed.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_algobj.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define T_free func_006C8E58

#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Sets an algorithm record to empty: no settings, no error, and its 8 bytes for the algorithm and the marks cleared
   to 0. Runs during the DNAS check, when B_CreateAlgorithmObject makes a record.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_AlgorithmConstructor(BsafeAlgorithmObj *obj)
{
    B_InfoCacheConstructor(&obj->cache);
    B_ExtendedErrorConstructor(&obj->extError);
    T_memset(&obj->sub, 0, 8);
}

/* Frees what an algorithm record holds: its error details, its algorithm (after the algorithm's own clean-up step),
   and its settings. Runs during the DNAS check, when a record is destroyed.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Checks that an algorithm record has its algorithm set and that it is of the expected class (scrambler,
   random-number maker and so on). Each class has its own "destroy" function, so the record's destroy function shows
   the class: the caller passes the class's destroy function as the mark to compare. Out: 0, BE_ALG_OPERATION_UNKNOWN
   for another class, or BE_ALGORITHM_NOT_SET when there is no algorithm.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_AlgorithmCheckType(BsafeAlgorithmObj *obj, void *expectedTag)
{
    BsafeAlgSub *sub = obj->sub;
    if (sub != 0)
        return ((void *)sub->base.destroy == expectedTag) ? 0 : BE_ALG_OPERATION_UNKNOWN;
    return BE_ALGORITHM_NOT_SET;
}

/* Checks that an algorithm record has an algorithm of the expected class and has been started (mark 1). Out: 0, the
   class check's error, or BE_ALGORITHM_NOT_INITIALIZED.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_AlgorithmCheckTypeAndInitFlag(BsafeAlgorithmObj *obj, void *expectedTag)
{
    int status = B_AlgorithmCheckType(obj, expectedTag);
    if (status != 0)
        return status;
    return (obj->flags & 1) ? 0 : BE_ALGORITHM_NOT_INITIALIZED;
}

/* Stores settings in an algorithm record and builds its algorithm from them. In: the record, the descriptor, the
   settings. A record that already holds settings takes only three late kinds, each while its mark allows: a starting
   value of 8 bytes (mark 2), a speed-up table (mark 4), and "change the starting value" (mark 8). Out: 0,
   BE_ALGORITHM_ALREADY_SET for any other late setting, the descriptor's store error, or BE_ALLOC when the algorithm
   cannot be built. Runs during the DNAS check, when a scrambler is set up.
   Name: RSA's, from the RCOM source in open-bn.

   Code note: the settings reach the descriptor's store function (AddInfo) without being named in the call: they stay
   where they came in, as the third value, and the game's code relies on that.

   Games: File 2 only.
   Versions: Japanese. */
int B_AlgorithmSetInfo(BsafeAlgorithmObj *obj, B_AlgorithmInfoType *typeId, void *info)
{
    B_AlgorithmInfoTypeVTable *vtbl;
    int status;
    (void)info;

    /* Settings already stored: allow only the three late kinds whose mark is on. */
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
/* Store the settings through the descriptor's own function. */
directSet:
    status = (*typeId->vTable->AddInfo)(typeId, obj);
    if (status != 0)
        return status;
    /* Descriptors that build an algorithm (most do) make it now; the record keeps it. */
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

/* Gives an algorithm record's settings of one kind. Settings already stored are given straight back; otherwise the
   descriptor's own function (MakeInfo) works them out from what is stored, and the answer is kept for next time.
   Out: 0, BE_ALGORITHM_NOT_SET when the record has no settings, or an error. Runs during the DNAS check, when a step
   needs a setting.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
