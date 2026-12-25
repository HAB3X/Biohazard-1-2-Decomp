// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_cfb.c */
/* NETDNAS.BIN and NETHTTP.BIN: the descriptor of the CFB chaining rule, from RSA's scrambling library (BSAFE). CFB
   turns a block scrambler into a stream: it scrambles the last output and mixes the result into the next few bits of
   data, so data of any length can be scrambled without filling. It starts from a starting value (a made-up block the
   caller gives). A descriptor is a fixed table that names one kind of scrambling job (or one kind of setting) and holds
   the routines that store its settings and build it; a caller picks a scrambler by giving an algorithm record (the
   record of one job) a descriptor and its settings, which are stored in the record's store of settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_cfb.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"



/* CFB's settings: the starting value and how many bits of data each step handles. */
typedef struct {
    /* 0x00 */ ITEM iv;
    /* 0x08 */ unsigned int transferSize;
} CFBParams; /* size = 0x0C */

extern B_AlgorithmInfoTypeVTable bsafe_ai_cfb_V_TABLE;
extern B_AlgorithmInfoType AIT_CFB;

/* Gives the descriptor for the CFB chaining rule. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_CFB(void **info)
{
    *info = &AIT_CFB;
    return 0;
}

/* Stores the CFB chaining rule's settings in a record's store of settings: its starting value (a copy of its bytes and
   their length) and how many bits of data it handles at each step. It also files a note for changing the starting value
   later (with AHFeedbackCipherReInitIV). Out: 0, or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AIT_CFBAddInfo(void *key, BsafeInfoCache *cache, unsigned int *header)
{
    CFBParams *params;
    AitInitVectorEntry *ivEntry;
    int status = B_MemoryPoolAlloc(&cache->pool, (void **)&params, 12);
    if (status != 0)
        return status;
    status = B_MemoryPoolAllocAndCopy(&cache->pool, (void **)&params->iv.data, (void *)header[0], header[1]);
    if (status != 0)
        return status;
    params->iv.len = header[1];
    params->transferSize = header[2];
    status = B_MemoryPoolAlloc(&cache->pool, (void **)&ivEntry, 8);
    if (status != 0)
        return status;
    ivEntry->params = params;
    ivEntry->reInitIV = AHFeedbackCipherReInitIV;
    status = B_InfoCacheAddInfo(cache, AIT_INIT_VECTOR, ivEntry);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(cache, key, params);
}
