// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_ecb.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_ecb.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_ecb.c
/*
 * The algorithm info type ECB (AI_ECB, AIT4ByteAddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

static int AIT4ByteAddInfo(void *key, void *cache, const void *src);

extern B_AlgorithmInfoTypeVTable bsafe_ai_ecb_V_TABLE;
extern B_AlgorithmInfoType AIT_ECB;

/* Hands back the descriptor for "no chaining (each block on its own)". (An algorithm is chosen in this library by
   passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_ECB(void **info)
{
    *info = &AIT_ECB;
    return 0;
}

/* Stores a 4-byte setting in an algorithm record under a descriptor.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int AIT4ByteAddInfo(void *key, void *cache, const void *src)
{
    void *entry;
    int status;

    status = B_MemoryPoolAlloc(cache, &entry, 4);
    if (status != 0)
        return status;
    T_memcpy(entry, src, 4);
    return B_InfoCacheAddInfo(cache, key, entry);
}
