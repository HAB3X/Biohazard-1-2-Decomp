// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (kit_des8.c). */

// src: OPENBN ref/rcom-1.1.0/kit_des8.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_KeyGetInfo func_006BCA88
#define B_MemoryPoolAllocAndCopy func_006BCD80

/*
 * KIT_DES8: the key info type of an 8-byte DES key, checked for parity.
 */

#include "openbn/rcom-1.1.0/bsafe_kitype.h"
#include "openbn/rcom-1.1.0/bsafe.h"


extern B_KeyInfoType KIT_DES8;

int KI_DES8(void **info)
{
    *info = &KIT_DES8;
    return 1;
}

int KIT_DES8AddInfo(void *ctx, void *header)
{
    void *entry;
    int status;

    status = B_MemoryPoolAllocAndCopy(ctx, &entry, header, 8);
    if (status != 0)
        return status;
    SetDESParity(entry);
    status = B_KeyAddItemInfo(ctx, entry, 8);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(ctx, &KIT_DES8, entry);
}

int KIT_DES8MakeInfo(void **out, void *key)
{
    int status = B_KeyGetInfo(key, out, &KIT_8Byte);
    if (status != 0)
        return status;
    return CheckDESParity(*out);
}
