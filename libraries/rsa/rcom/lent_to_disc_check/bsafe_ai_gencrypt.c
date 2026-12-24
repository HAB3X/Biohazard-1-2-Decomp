// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_gencrypt.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_gencrypt.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_gencrypt.c
/*
 * The algorithm info type GenericCrypt (AI_GenericCrypt, AIT_GenericCryptAddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"


extern B_AlgorithmInfoTypeVTable bsafe_ai_gencrypt_V_TABLE;
extern B_AlgorithmInfoType AIT_GenericCrypt;

/* Hands back the descriptor for "a scrambler named at run time". (An algorithm is chosen in this library by passing
   one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_GenericCrypt(void **info)
{
    *info = &AIT_GenericCrypt;
    return 0;
}

/* Stores a setting made of bytes and a length, keeping its own copy of the bytes.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
