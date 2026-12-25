// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_keyinfo.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), storing a key in a key
   record and reading it back, through its key descriptor. The DNAS check (Sony's disc and network check, run before
   File 2 goes online) uses this library to scramble, unscramble and check its data; the player sees only the check's
   progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator).
   Words such as key record and descriptor are explained in libraries/README.md.
   Built into the game: B_KeyAddItemInfo. The others are not (each says why).
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_keyinfo.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940

#include "rcom/bsafe.h"
#include "rcom/bsafe_kitype.h"

/* Stores a key in a key record that has none yet, through the descriptor's own store function (AddInfo). Out: 0,
   BE_KEY_OBJ when there is no record, BE_KEY_ALREADY_SET when it already holds a key, or the store function's error.
   Not built into the game: INSDNAS uses its own copy, func_006BCA50, in func_00BECF90_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_KeySetInfo(BsafeKeyObj *key, B_KeyInfoType *infoType, void *info)
{
    if (key == 0)
        return BE_KEY_OBJ;
    if (key->cache.itemCount != 0)
        return BE_KEY_ALREADY_SET;
    return (*infoType->AddInfo)(key, info);
}

/* Gives a key record's key in one form. A form already stored is given straight back; otherwise the descriptor's own
   function (MakeInfo) works it out from the stored key, and the answer is kept for next time. Out: 0, BE_KEY_OBJ,
   BE_KEY_NOT_SET when the record has no key, or an error.
   Not built into the game: INSDNAS uses its own copy, func_006BCA88, in func_00BECFC8_f2.c (this one's bytes
   differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_KeyGetInfo(BsafeKeyObj *key, void **info, B_KeyInfoType *infoType)
{
    int status;
    if (key == 0)
        return BE_KEY_OBJ;
    if (key->cache.itemCount == 0)
        return BE_KEY_NOT_SET;
    status = B_InfoCacheFindInfo(&key->cache, info, infoType);
    if (status == 0)
        return 0;
    status = (*infoType->MakeInfo)(info, key);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(&key->cache, infoType, *info);
}

/* Stores a key given as plain bytes and a length in a key record, as an 8-byte entry (where the bytes are, how
   many). The bytes themselves are not copied, so the caller must keep them. Out: 0, or BE_ALLOC when memory runs
   out. Runs during the DNAS check, when a key's bytes are stored.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_KeyAddItemInfo(BsafeKeyObj *key, unsigned char *data, unsigned int len)
{
    ITEM *item;
    int status = B_MemoryPoolAlloc(&key->cache.pool, (void **)&item, 8);
    if (status != 0)
        return status;
    item->data = data;
    item->len = len;
    return B_InfoCacheAddInfo(&key->cache, &KITItem, item);
}

/* Counts the bits a number really uses, for a number stored highest byte first (as keys are); 0 for a number that is
   all zeros. For example 00 00 01 FF uses 9 bits.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_IntegerBits(const unsigned char *data, unsigned int len)
{
    unsigned int i;
    unsigned int bits;
    unsigned int mask;
    unsigned char byte;

    /* Skip the zero bytes at the front; all zeros gives 0. */
    for (i = 0; i < len && data[i] == 0; i++)
        ;
    if (i == len)
        return 0;
    /* In the first byte in use, take off one bit for each zero bit above its highest one bit. */
    byte = data[i++];
    bits = 8;
    for (mask = 0x80; (byte & mask) == 0; mask >>= 1)
        bits--;
    /* Add 8 bits for every byte after it. */
    return (len - i) * 8 + bits;
}
