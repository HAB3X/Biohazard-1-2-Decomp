// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > ki.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (ki.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/ki.c
/* This overlay's C already defines these under their address names. */
#define B_MemoryPoolAllocAndCopy func_006BCD80

/*
 * KITItem: the key info type of a generic {data, len} item (KI_Item, KITItemAddInfo).
 */
#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"

extern B_KeyInfoType KITItem;

/* Hands back the descriptor for a key given as plain bytes and a length. (A key is put into a key record, or read
   back from it, by naming one of these forms.) Out: 1.
   Games: File 2 only.
   Versions: Japanese. */
int KI_Item(void **info)
{
    *info = &KITItem;
    return 1;
}

/* Stores a key given as plain bytes: copies the bytes into the key record and notes their length. Out: 0, or an
   error.
   Games: File 2 only.
   Versions: Japanese. */
int KITItemAddInfo(void *ctx, unsigned int *header)
{
    void *entry;
    int status;

    status = B_MemoryPoolAllocAndCopy(ctx, &entry, (void *)header[0], header[1]);
    if (status != 0)
        return status;
    return B_KeyAddItemInfo(ctx, entry, header[1]);
}
