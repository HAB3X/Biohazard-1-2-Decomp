// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_cfb.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_cfb.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_MemoryPoolAllocAndCopy func_006BCD80

/*
 * The algorithm info type CFB (AI_CFB, AIT_CFBAddInfo).
 */
#include "openbn/rcom-1.1.0/bsafe.h"
#include "openbn/rcom-1.1.0/bsafe_aitype.h"
#include "openbn/rcom-1.1.0/ah.h"



/* CFB parameters: the IV and the number of bits fed back per step. */
typedef struct {
    /* 0x00 */ ITEM iv;
    /* 0x08 */ unsigned int transferSize;
} CFBParams; /* size = 0x0C */

extern B_AlgorithmInfoTypeVTable bsafe_ai_cfb_V_TABLE;
extern B_AlgorithmInfoType AIT_CFB;

int AI_CFB(void **info)
{
    *info = &AIT_CFB;
    return 0;
}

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
