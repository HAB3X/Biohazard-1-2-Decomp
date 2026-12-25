// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > kit_24byte.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (kit_24byte.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/kit_24byte.c
/*
 * KIT_24Byte: the key info type of a 24-byte key, copied as is.
 */

#include "rcom/aglobal.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"


extern B_KeyInfoType KIT_24Byte;

/* Hands back the descriptor for a key given as exactly 24 bytes (a triple DES key). (A key is put into a key record, or
   read back from it, by naming one of these forms.) Out: 1.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KI_24Byte(void **info)
{
    *info = &KIT_24Byte;
    return 1;
}

/* Stores a 24-byte key in a key record. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Gives a key record's key as 24 bytes, from a key stored as plain bytes, which must be 24 long. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
