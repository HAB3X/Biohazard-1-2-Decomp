// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_key.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), key records: making,
   destroying and checking them, and giving them keys. The DNAS check (Sony's disc and network check, run before File
   2 goes online) uses this library to scramble, unscramble and check its data; the player sees only the check's
   progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator).
   Words such as key record, descriptor and pointer are explained in libraries/README.md. A key descriptor function
   (KI_...) answers 1 when it hands back its descriptor, unlike the algorithm ones (AI_...), which answer 0; so here
   a 0 answer is the error.
   Built into the game: B_CreateKeyObject. The others are not (each says why).
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_key.c
#include "rcom/bsafe.h"

/* The tag KeyWrapCheck checks in a key object. */
extern void *bsafe_key_bsafeKeyObjTag;

/* Makes an empty key record. A key is kept in one of these and can be given, or read back, in several forms (plain
   bytes, an RSA public key, a packed key). In: where to put the new record. Out: 0, or BE_ALLOC when memory runs
   out.
   Runs during the DNAS check, before it gives a scrambler a key.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_CreateKeyObject(BsafeKeyObj **outKey)
{
    BsafeKeyObj *key = T_malloc(sizeof(BsafeKeyObj));
    *outKey = key;
    if (key == 0)
        return BE_ALLOC;
    B_InfoCacheConstructor(&key->cache);
    B_ExtendedErrorConstructor(&key->extError);
    /* Stamp the record with the library's key mark and its own address, which KeyWrapCheck tests later to know the
       record is real. */
    key->tag = &bsafe_key_bsafeKeyObjTag;
    key->selfCheck = key;
    return 0;
}

/* Gives the extra details a key record kept about its last error: a block of bytes (where and how long; for example
   the name of a packed item that could not be read) and an error number.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_GetKeyExtendedErrorInfo(BsafeKeyObj *key, int *errorData, void **errorCode)
{
    BsafeExtendedError *ee = &key->extError;
    errorData[1] = ee->resizeCtx.size;
    errorData[0] = (int)ee->resizeCtx.dataPtr;
    *errorCode = (void *)key->extError.errorCode;
}

/* Frees a key record and sets the caller's pointer (the value that held the record's place) to nothing. A record
   that fails KeyWrapCheck is not freed; only the pointer is cleared.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_DestroyKeyObject(BsafeKeyObj **pKey)
{
    BsafeKeyObj *key = *pKey;
    if (key != 0) {
        int status = KeyWrapCheck(key);
        if (status != 0) {
            *pKey = 0;
            return;
        }
        key->selfCheck = 0;
        B_ExtendedErrorDestructor(&key->extError);
        B_MemoryPoolDestructor(&key->cache.pool);
        T_free(key);
        *pKey = 0;
    }
}

/* Gives a key record its key. In: the record, a key descriptor function (a small function that hands back a
   descriptor), and the key in that descriptor's form. Out: 0, the record check's error, BE_ALG_OPERATION_UNKNOWN
   when the descriptor function answers 0, or B_KeySetInfo's answer.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_SetKeyInfo(BsafeKeyObj *key, BsafeInfoChooser chooser, void *info)
{
    void *typeId;
    int status = KeyWrapCheck(key);
    if (status != 0)
        return status;
    if (chooser(&typeId) == 0)
        return BE_ALG_OPERATION_UNKNOWN;
    return B_KeySetInfo(key, typeId, info);
}

/* Gives back a key record's key in the form a key descriptor function names. Out: 0, the record check's error,
   BE_ALG_OPERATION_UNKNOWN when the descriptor function answers 0, or B_KeyGetInfo's answer.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_GetKeyInfo(void *info, BsafeKeyObj *key, BsafeInfoChooser chooser)
{
    void *typeId;
    int status = KeyWrapCheck(key);
    if (status != 0)
        return status;
    if (chooser(&typeId) == 0)
        return BE_ALG_OPERATION_UNKNOWN;
    return B_KeyGetInfo(key, info, typeId);
}

/* Checks that a pointer really leads to a key record: its mark must be the library's key mark, and its address of
   itself its own address (B_CreateKeyObject stamps both). No record at all (0) is allowed. Out: 0, or BE_KEY_OBJ.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KeyWrapCheck(BsafeKeyObj *key)
{
    if (key == 0)
        return 0;
    if (key->selfCheck == key && key->tag == &bsafe_key_bsafeKeyObjTag)
        return 0;
    return BE_KEY_OBJ;
}
