// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_choose_null.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_choose_null.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_choose_null.c
/*
 * AITChooseEncryptNewHandler and AITNullAddInfo: the methods of AITChooseEncryptNull_V_TABLE, shared
 * by the algorithm info types without parameters.
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"


extern B_AlgorithmInfoTypeVTable AITChooseEncryptNull_V_TABLE;

/* Builds a pick-at-start scrambler record from the settings stored under a descriptor; 0 when there are none.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AITChooseEncryptNewHandler(void *key, BsafeAlgorithmObj *algorithm)
{
    void *found;
    if (B_InfoCacheFindInfo(&algorithm->cache, &found, key) != 0)
        return 0;
    return (int)AHChooseEncryptConstructor2(0, &algorithm->extError, key, found);
}

/* Registers a descriptor that has no settings to store.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AITNullAddInfo(void *key, BsafeInfoCache *cache, void **header)
{
    return B_InfoCacheAddInfo(cache, key, 0);
}
