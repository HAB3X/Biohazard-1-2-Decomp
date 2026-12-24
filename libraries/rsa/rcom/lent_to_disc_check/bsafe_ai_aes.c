// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_aes.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_aes.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_aes.c
/*
 * The algorithm info types of AES in ECB mode (AI_AES_ECB, AI_AES128/192/256_ECB).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"

static int AITECBNewHandler(void *key, BsafeAlgorithmObj *algorithm);

extern B_AlgorithmInfoTypeVTable bsafe_ai_aes_V_TABLE;
extern B_AlgorithmInfoType AIT_AES_ECB;
extern B_AlgorithmInfoType AIT_AES128_ECB;
extern B_AlgorithmInfoType AIT_AES192_ECB;
extern B_AlgorithmInfoType AIT_AES256_ECB;

/* Hands back the descriptor for "AES (a standard block scrambler) with no chaining, any key size". (An algorithm is
   chosen in this library by passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_AES_ECB(void **info)
{
    *info = &AIT_AES_ECB;
    return 0;
}

/* Hands back the descriptor for "AES with a 128-bit key and no chaining". (An algorithm is chosen in this library by
   passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_AES128_ECB(void **info)
{
    *info = &AIT_AES128_ECB;
    return 0;
}

/* Hands back the descriptor for "AES with a 192-bit key and no chaining". (An algorithm is chosen in this library by
   passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_AES192_ECB(void **info)
{
    *info = &AIT_AES192_ECB;
    return 0;
}

/* Hands back the descriptor for "AES with a 256-bit key and no chaining". (An algorithm is chosen in this library by
   passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_AES256_ECB(void **info)
{
    *info = &AIT_AES256_ECB;
    return 0;
}

/* Stores AES's one setting: its block size, 16 bytes.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AIT_AESAddInfo(void *key, BsafeInfoCache *cache)
{
    void *entry;
    int status = B_MemoryPoolAlloc(&cache->pool, &entry, 4);
    if (status != 0)
        return status;
    *(unsigned int *)entry = 16;
    return B_InfoCacheAddInfo(cache, key, entry);
}


/* Builds a chained scrambler already tied to "no chaining" (each block on its own).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int AITECBNewHandler(void *key, BsafeAlgorithmObj *algorithm)
{
    void *found;

    if (B_InfoCacheFindInfo(&algorithm->cache, &found, key) != 0)
        return 0;
    return (int)AHFeedbackCipherConstructor(0, &algorithm->extError, key, 0,
                                            &AIT_ECB, found, 0, 3);
}
