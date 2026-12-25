// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_alg.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), algorithm records: making
   and destroying them, giving them settings, and checking that a record is real. The DNAS check (Sony's disc and
   network check, run before File 2 goes online) uses this library to scramble, unscramble and check its data; the
   player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published
   source of Sony's BB Navigator). Words such as algorithm record, descriptor and pointer are explained in
   libraries/README.md.
   Built into the game: B_CreateAlgorithmObject, B_ExtendedErrorDestructor and B_ExtendedErrorConstructor. The others
   are not (each says why).
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_alg.c
#include "rcom/bsafe.h"

/* The tag AlgorithmWrapCheck checks in an algorithm object. */
extern void *bsafe_alg_bsafeAlgObjTag;

/* Makes an empty algorithm record. Every use of the scrambler library starts here: make a record, give it a
   descriptor and settings, start it with a key, feed it data, finish. In: where to put the new record. Out: 0, or
   BE_ALLOC when memory runs out. Runs during the DNAS check, each time it sets up a scrambler.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_CreateAlgorithmObject(BsafeAlgorithmObj **outObj)
{
    BsafeAlgorithmObj *obj = T_malloc(sizeof(BsafeAlgorithmObj));
    *outObj = obj;
    if (obj == 0)
        return BE_ALLOC;
    B_AlgorithmConstructor(obj);
    /* Stamp the record with the library's mark and its own address, which AlgorithmWrapCheck tests later to know the
       record is real. */
    obj->tag = &bsafe_alg_bsafeAlgObjTag;
    obj->selfCheck = obj;
    return 0;
}

/* Gives the extra details an algorithm record kept about its last error: a block of bytes (where and how long; for
   example the name of a packed item that could not be read) and an error number.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_GetExtendedErrorInfo(BsafeAlgorithmObj *obj, int *errorData, void **errorCode)
{
    BsafeExtendedError *ee = &obj->extError;
    errorData[1] = ee->resizeCtx.size;
    errorData[0] = (int)ee->resizeCtx.dataPtr;
    *errorCode = (void *)obj->extError.errorCode;
}

/* Frees the extra error details of an algorithm record (their block of bytes). Runs during the DNAS check, when a
   record is destroyed.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_ExtendedErrorDestructor(BsafeExtendedError *ee)
{
    if (ee != 0) {
        ResizeContextDestructor(&ee->resizeCtx);
    }
}

/* Sets an algorithm record's extra error details to "no error": no bytes, number 0. Runs during the DNAS check, when
   a record is made.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_ExtendedErrorConstructor(BsafeExtendedError *ee)
{
    ResizeContextConstructor(&ee->resizeCtx);
    ee->errorCode = 0;
}

/* Frees an algorithm record and sets the caller's pointer (the value that held the record's place) to nothing. A
   record that fails AlgorithmWrapCheck is not freed; only the pointer is cleared.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_DestroyAlgorithmObject(BsafeAlgorithmObj **pObj)
{
    BsafeAlgorithmObj *obj = *pObj;
    int status = AlgorithmWrapCheck(obj);
    if (status != 0) {
        *pObj = 0;
        return;
    }
    /* Clear the record's address of itself, so a stale pointer to it fails the check. */
    obj->selfCheck = 0;
    B_AlgorithmDestructor(obj);
    T_free(obj);
    *pObj = 0;
}

/* Gives an algorithm record its algorithm and settings. In: the record, a descriptor function (a small function that
   hands back a descriptor), and the settings. Out: 0, the record check's error, BE_KEY_OPERATION_UNKNOWN when the
   descriptor function fails (it answers 0 on success), or B_AlgorithmSetInfo's answer.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_SetAlgorithmInfo(BsafeAlgorithmObj *obj, BsafeInfoChooser infoType, void *info)
{
    void *typeId;
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    if (infoType(&typeId) != 0)
        return BE_KEY_OPERATION_UNKNOWN;
    return B_AlgorithmSetInfo(obj, typeId, info);
}

/* Gives back an algorithm record's settings of the kind a descriptor function names. Out: 0, the record check's
   error, BE_KEY_OPERATION_UNKNOWN when the descriptor function fails, or B_AlgorithmGetInfo's answer.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_GetAlgorithmInfo(void *info, BsafeAlgorithmObj *obj, BsafeInfoChooser infoType)
{
    void *typeId;
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    if (infoType(&typeId) != 0)
        return BE_KEY_OPERATION_UNKNOWN;
    return B_AlgorithmGetInfo(obj, info, typeId);
}

/* Checks that a pointer really leads to an algorithm record: the record's mark must be the library's, and its
   address of itself must be its own address (B_CreateAlgorithmObject stamps both). Out: 0, or BE_ALGORITHM_OBJ.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_r8c_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AlgorithmWrapCheck(BsafeAlgorithmObj *obj)
{
    if (obj != 0 && obj->selfCheck == obj && obj->tag == &bsafe_alg_bsafeAlgObjTag)
        return 0;
    return BE_ALGORITHM_OBJ;
}

/* Checks an optional random-number maker: none at all is allowed; one that is given must be a real algorithm record.
   Out: 0, or BE_RANDOM_OBJ.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_r8c_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int RandomAlgorithmCheck(BsafeAlgorithmObj *randomAlg)
{
    int status;
    if (randomAlg == 0)
        return 0;
    status = AlgorithmWrapCheck(randomAlg);
    return status == 0 ? 0 : BE_RANDOM_OBJ;
}
