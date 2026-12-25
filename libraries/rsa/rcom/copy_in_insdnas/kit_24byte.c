// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > kit_24byte.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, the key descriptor for a key of exactly 24
   bytes (a triple DES key: three 8-byte DES keys). The DNAS check (Sony's disc and network check, run before File 2
   goes online) uses the library to scramble, unscramble and check its data; the player sees only the check's
   progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator).
   Words such as descriptor and key record are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/kit_24byte.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_KeyGetInfo func_006BCA88
#define B_MemoryPoolAllocAndCopy func_006BCD80


#include "rcom/aglobal.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"

extern B_KeyInfoType KIT_24Byte;

/* Hands back the key descriptor for a key given as exactly 24 bytes. A key is put into a key record, or read back
   from it, by naming one of these forms. Out: 1 (key descriptor functions answer 1 when they hand one back).
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KI_24Byte(void **info)
{
    *info = &KIT_24Byte;
    return 1;
}

/* Stores a 24-byte key in a key record. The copy is stored twice over: once as plain bytes, so any form that starts
   from plain bytes can be worked out from it, and once as the 24-byte form itself, so asking for that form finds it
   straight away. Out: 0, or BE_ALLOC when memory runs out. Runs during the DNAS check, when a triple DES scrambler
   gets its key.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KIT_24ByteAddInfo(void *ctx, void *header)
{
    void *entry;
    int status;

    status = B_MemoryPoolAllocAndCopy(ctx, &entry, header, 24);
    if (status != 0)
        return status;
    status = B_KeyAddItemInfo(ctx, entry, 24);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(ctx, &KIT_24Byte, entry);
}

/* Gives a key record's key as 24 bytes, worked out from a key stored as plain bytes, which must be 24 long. Out: 0,
   or BE_WRONG_KEY_INFO for another length. Runs during the DNAS check, when a triple DES scrambler starts with a key
   given as plain bytes.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KIT_24ByteMakeInfo(unsigned char **out, void *key)
{
    ITEM *data;
    int status = B_KeyGetInfo(key, (void **)&data, &KITItem);
    if (status != 0)
        return status;
    if (data->len != 24)
        return BE_WRONG_KEY_INFO;
    *out = data->data;
    return 0;
}
