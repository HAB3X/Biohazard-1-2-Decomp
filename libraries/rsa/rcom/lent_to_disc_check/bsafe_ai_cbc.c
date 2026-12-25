// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_cbc.c */
/* NETDNAS.BIN and NETHTTP.BIN: the descriptor of the usual chaining rule, CBC, from RSA's scrambling library (BSAFE). A
   chaining rule mixes each block with the one before so equal blocks do not come out equal; CBC mixes each block with
   the scrambled block before it, and the first with a starting value (a made-up block the caller gives). A descriptor
   is a fixed table that names one kind of scrambling job (or one kind of setting) and holds the routines that store its
   settings and build it; a caller picks a scrambler by giving an algorithm record (the record of one job) a descriptor
   and its settings, which are stored in the record's store of settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_cbc.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"



extern B_AlgorithmInfoTypeVTable bsafe_ai_cbc_V_TABLE;
extern B_AlgorithmInfoType AIT_CBC;

/* Gives the descriptor for the CBC chaining rule. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_CBC(void **info)
{
    *info = &AIT_CBC;
    return 0;
}

/* Stores the CBC chaining rule's one setting, its starting value (a copy of its bytes and their length), in a record's
   store of settings. It also files a note for changing the starting value later (with AHFeedbackCipherReInitIV), under
   the starting-value descriptor. Out: 0, or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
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
