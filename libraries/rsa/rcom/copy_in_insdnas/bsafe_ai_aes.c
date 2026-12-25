// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_aes.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_aes.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_aes.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940

/*
 * The algorithm info types of AES in ECB mode (AI_AES_ECB, AI_AES128/192/256_ECB).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"

/* Hands back the descriptor for "AES (a standard block scrambler) with no chaining, any key size". (An algorithm is
   chosen in this library by passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Name: RCOM's own name, from its published source (bsafe_ai_aes.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AI_AES_ECB(void **info)
{
    *info = &AIT_AES_ECB;
    return 0;
}

/* Hands back the descriptor for "AES with a 128-bit key and no chaining". (An algorithm is chosen in this library by
   passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Name: RCOM's own name, from its published source (bsafe_ai_aes.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AI_AES128_ECB(void **info)
{
    *info = &AIT_AES128_ECB;
    return 0;
}

/* Hands back the descriptor for "AES with a 192-bit key and no chaining". (An algorithm is chosen in this library by
   passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Name: RCOM's own name, from its published source (bsafe_ai_aes.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AI_AES192_ECB(void **info)
{
    *info = &AIT_AES192_ECB;
    return 0;
}

/* Hands back the descriptor for "AES with a 256-bit key and no chaining". (An algorithm is chosen in this library by
   passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Name: RCOM's own name, from its published source (bsafe_ai_aes.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AI_AES256_ECB(void **info)
{
    *info = &AIT_AES256_ECB;
    return 0;
}

/* Stores AES's one setting: its block size, 16 bytes.
   Name: RCOM's own name, from its published source (bsafe_ai_aes.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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
   Name: RCOM's own name, from its published source (bsafe_ai_aes.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
static int AITECBNewHandler(void *key, BsafeAlgorithmObj *algorithm)
{
    void *found;

    if (B_InfoCacheFindInfo(&algorithm->cache, &found, key) != 0)
        return 0;
    return (int)AHFeedbackCipherConstructor(0, &algorithm->extError, key, 0,
                                            &AIT_ECB, found, 0, 3);
}
