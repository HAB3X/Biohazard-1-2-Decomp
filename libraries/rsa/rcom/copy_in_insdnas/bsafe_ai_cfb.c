// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_cfb.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_cfb.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_cfb.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_MemoryPoolAllocAndCopy func_006BCD80

/*
 * The algorithm info type CFB (AI_CFB, AIT_CFBAddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"

/* CFB parameters: the IV and the number of bits fed back per step. */
typedef struct {
    /* 0x00 */ ITEM iv;
    /* 0x08 */ unsigned int transferSize;
} CFBParams; /* size = 0x0C */

/* Hands back the descriptor for "the chaining rule that turns a block scrambler into a stream". (An algorithm is
   chosen in this library by passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Name: RCOM's own name, from its published source (bsafe_ai_cfb.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AI_CFB(void **info)
{
    *info = &AIT_CFB;
    return 0;
}

/* Stores the stream-style chaining rule's settings: its starting value and how many bits it handles at a step.
   Name: RCOM's own name, from its published source (bsafe_ai_cfb.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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
