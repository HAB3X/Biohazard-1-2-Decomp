// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_gencrypt.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_gencrypt.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_gencrypt.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_MemoryPoolAllocAndCopy func_006BCD80

/*
 * The algorithm info type GenericCrypt (AI_GenericCrypt, AIT_GenericCryptAddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Hands back the descriptor for "a scrambler named at run time". (An algorithm is chosen in this library by passing
   one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
int AI_GenericCrypt(void **info)
{
    *info = &AIT_GenericCrypt;
    return 0;
}

/* Stores a setting made of bytes and a length, keeping its own copy of the bytes.
   Games: File 2 only.
   Versions: Japanese. */
int AIT_GenericCryptAddInfo(void *key, BsafeInfoCache *cache, void **header)
{
    ITEM *entry;
    int status = B_MemoryPoolAlloc(&cache->pool, (void **)&entry, 8);
    if (status != 0)
        return status;
    status = B_MemoryPoolAllocAndCopy(&cache->pool, (void **)&entry->data, header[0], (unsigned int)header[1]);
    if (status != 0)
        return status;
    entry->len = (unsigned int)header[1];
    return B_InfoCacheAddInfo(cache, key, entry);
}
