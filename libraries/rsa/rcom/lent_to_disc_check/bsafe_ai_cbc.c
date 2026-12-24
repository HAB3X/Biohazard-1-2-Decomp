// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_cbc.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_cbc.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_cbc.c
/*
 * The algorithm info type CBC (AI_CBC, AIT_CBCAddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"



extern B_AlgorithmInfoTypeVTable bsafe_ai_cbc_V_TABLE;
extern B_AlgorithmInfoType AIT_CBC;

/* Hands back the descriptor for "the usual chaining rule (each block is mixed with the scrambled block before it)".
   (An algorithm is chosen in this library by passing one of these descriptors, with its settings, to an algorithm
   record.) Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_CBC(void **info)
{
    *info = &AIT_CBC;
    return 0;
}

/* Stores the usual chaining rule's setting, its starting value, with a copy kept where "change the starting value"
   can find it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AIT_CBCAddInfo(void *key, BsafeInfoCache *cache, void **header)
{
    ITEM *iv;
    AitInitVectorEntry *ivEntry;
    int status = B_MemoryPoolAlloc(&cache->pool, (void **)&iv, 8);
    if (status != 0)
        return status;
    status = B_MemoryPoolAllocAndCopy(&cache->pool, (void **)&iv->data, header[0], (unsigned int)header[1]);
    if (status != 0)
        return status;
    iv->len = (unsigned int)header[1];
    status = B_MemoryPoolAlloc(&cache->pool, (void **)&ivEntry, 8);
    if (status != 0)
        return status;
    ivEntry->params = iv;
    ivEntry->reInitIV = AHFeedbackCipherReInitIV;
    status = B_InfoCacheAddInfo(cache, AIT_INIT_VECTOR, ivEntry);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(cache, key, iv);
}
