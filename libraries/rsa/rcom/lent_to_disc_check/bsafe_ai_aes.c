// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_aes.c */
/* NETDNAS.BIN and NETHTTP.BIN: the descriptors of AES with no chaining, from RSA's scrambling library (BSAFE). AES is a
   standard block scrambler: it scrambles 16-byte blocks with a key of 16, 24 or 32 bytes (128, 192 or 256 bits). No
   chaining (ECB) scrambles each block on its own. A descriptor is a fixed table that names one kind of scrambling job
   (or one kind of setting) and holds the routines that store its settings and build it; a caller picks a scrambler by
   giving an algorithm record (the record of one job) a descriptor and its settings, which are stored in the record's
   store of settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_aes.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"

static int AITECBNewHandler(void *key, BsafeAlgorithmObj *algorithm);

extern B_AlgorithmInfoTypeVTable bsafe_ai_aes_V_TABLE;
extern B_AlgorithmInfoType AIT_AES_ECB;
extern B_AlgorithmInfoType AIT_AES128_ECB;
extern B_AlgorithmInfoType AIT_AES192_ECB;
extern B_AlgorithmInfoType AIT_AES256_ECB;

/* Gives the descriptor for AES with no chaining and a key of any of its sizes. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_AES_ECB(void **info)
{
    *info = &AIT_AES_ECB;
    return 0;
}

/* Gives the descriptor for AES with a 16-byte (128-bit) key and no chaining. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_AES128_ECB(void **info)
{
    *info = &AIT_AES128_ECB;
    return 0;
}

/* Gives the descriptor for AES with a 24-byte (192-bit) key and no chaining. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_AES192_ECB(void **info)
{
    *info = &AIT_AES192_ECB;
    return 0;
}

/* Gives the descriptor for AES with a 32-byte (256-bit) key and no chaining. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_AES256_ECB(void **info)
{
    *info = &AIT_AES256_ECB;
    return 0;
}

/* Stores AES's one setting, its block size of 16 bytes, in a record's store of settings under the descriptor given.
   Out: 0, or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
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


/* Builds a chained scrambler for an AES descriptor when a job starts: the block scrambler is AES with the stored
   setting, the chaining rule is no chaining (each block on its own), and there is no filling (chaining kind 3). Out:
   the new record; or 0 when no settings were stored or memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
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
