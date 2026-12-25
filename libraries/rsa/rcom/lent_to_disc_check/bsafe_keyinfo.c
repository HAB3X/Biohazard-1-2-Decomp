// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_keyinfo.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_keyinfo.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_keyinfo.c
/*
 * B_KeySetInfo, B_KeyGetInfo and B_KeyAddItemInfo: the info of a key object, through its key info
 * type.
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_kitype.h"



/* Stores a key in a key record that has none yet. Out: 0, or an error when it already has one.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_KeySetInfo(BsafeKeyObj *key, B_KeyInfoType *infoType, void *info)
{
    if (key == 0)
        return BE_KEY_OBJ;
    if (key->cache.itemCount != 0)
        return BE_KEY_ALREADY_SET;
    return (*infoType->AddInfo)(key, info);
}

/* Gives a key record's key in one form: from what is stored, or converted on request and then kept. Out: 0, or an error
   when no key is set.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Stores a key given as plain bytes and a length in a key record. The bytes are not copied. Out: 0, or an error when
   memory runs out.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Counts the binary digits (bits; 8 to a byte) a number really uses, for a number stored highest byte first; 0 for a
   number that is all zeros. The RSA routines use it to refuse keys longer than 2,048 bits.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_IntegerBits(const unsigned char *data, unsigned int len)
{
    unsigned int i;
    unsigned int bits;
    unsigned int mask;
    unsigned char byte;

    for (i = 0; i < len && data[i] == 0; i++)
        ;
    if (i == len)
        return 0;
    byte = data[i++];
    bits = 8;
    for (mask = 0x80; (byte & mask) == 0; mask >>= 1)
        bits--;
    return (len - i) * 8 + bits;
}
