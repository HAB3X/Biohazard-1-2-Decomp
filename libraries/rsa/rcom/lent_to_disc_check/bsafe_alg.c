// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_alg.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_alg.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_alg.c
/*
 * Algorithm objects of BSAFE: creating and destroying them, their information and checks.
 */
#include "rcom/bsafe.h"

/* The tag AlgorithmWrapCheck checks in an algorithm object. */
extern void *bsafe_alg_bsafeAlgObjTag;


/* Makes an empty algorithm record. Every use of the scrambler library starts here: make a record, give it a
   descriptor and settings, start it with a key, feed it data, finish. Out: 0, or an error when memory runs out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_CreateAlgorithmObject(BsafeAlgorithmObj **outObj)
{
    BsafeAlgorithmObj *obj = T_malloc(sizeof(BsafeAlgorithmObj));
    *outObj = obj;
    if (obj == 0)
        return BE_ALLOC;
    B_AlgorithmConstructor(obj);
    obj->tag = &bsafe_alg_bsafeAlgObjTag;
    obj->selfCheck = obj;
    return 0;
}

/* Gives the extra details an algorithm record kept about its last error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void B_GetExtendedErrorInfo(BsafeAlgorithmObj *obj, int *errorData, void **errorCode)
{
    BsafeExtendedError *ee = &obj->extError;
    errorData[1] = ee->resizeCtx.size;
    errorData[0] = (int)ee->resizeCtx.dataPtr;
    *errorCode = (void *)obj->extError.errorCode;
}

/* Frees the extra error details.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void B_ExtendedErrorDestructor(BsafeExtendedError *ee)
{
    if (ee != 0) {
        ResizeContextDestructor(&ee->resizeCtx);
    }
}

/* Sets the extra error details to "no error".
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void B_ExtendedErrorConstructor(BsafeExtendedError *ee)
{
    ResizeContextConstructor(&ee->resizeCtx);
    ee->errorCode = 0;
}

/* Frees an algorithm record and sets the caller's pointer to nothing. A record that is not valid is left alone.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void B_DestroyAlgorithmObject(BsafeAlgorithmObj **pObj)
{
    BsafeAlgorithmObj *obj = *pObj;
    int status = AlgorithmWrapCheck(obj);
    if (status != 0) {
        *pObj = 0;
        return;
    }
    obj->selfCheck = 0;
    B_AlgorithmDestructor(obj);
    T_free(obj);
    *pObj = 0;
}

/* Gives an algorithm record its algorithm and settings, named by a descriptor function. Out: 0, or an error for an
   invalid record or descriptor.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Gives back an algorithm record's settings in the form a descriptor names. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Checks that a pointer really is an algorithm record, by its mark and its pointer to itself. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AlgorithmWrapCheck(BsafeAlgorithmObj *obj)
{
    if (obj != 0) {
        if (obj->selfCheck == obj) {
            if (obj->tag == &bsafe_alg_bsafeAlgObjTag)
                goto success;
        }
    }
    return BE_ALGORITHM_OBJ;
success:
    return 0;
}

/* Checks an optional random-number maker: none at all is allowed; one that is given must be a valid algorithm
   record. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int RandomAlgorithmCheck(BsafeAlgorithmObj *randomAlg)
{
    int status;
    if (randomAlg == 0)
        return 0;
    status = AlgorithmWrapCheck(randomAlg);
    return status == 0 ? 0 : BE_RANDOM_OBJ;
}
