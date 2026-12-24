// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_rc2.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_rc2.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_rc2.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940

/*
 * The algorithm info type RC2 (AI_RC2, AIT_RC2AddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Hands back the descriptor for "the RC2 block scrambler". (An algorithm is chosen in this library by passing one of
   these descriptors, with its settings, to an algorithm record.) Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
int AI_RC2(void **info)
{
    *info = &AIT_RC2;
    return 0;
}

/* Stores RC2's one setting, its effective key size, after checking it is in range.
   Games: File 2 only.
   Versions: Japanese. */
int AIT_RC2AddInfo(void *key, BsafeInfoCache *cache, unsigned int *header)
{
    unsigned int *entry;
    int status;
    if (header[0] >= 1025)
        return BE_ALGORITHM_INFO;
    status = B_MemoryPoolAlloc(&cache->pool, (void **)&entry, 4);
    if (status != 0)
        return status;
    *entry = header[0];
    return B_InfoCacheAddInfo(cache, key, entry);
}
