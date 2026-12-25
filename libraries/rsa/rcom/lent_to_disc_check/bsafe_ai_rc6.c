// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_rc6.c */
/* NETDNAS.BIN and NETHTTP.BIN: the descriptor of the RC6 block scrambler, from RSA's scrambling library (BSAFE). RC6 is
   one of RSA's block scramblers; it scrambles 16-byte blocks in rounds (each round mixes the block once more). A
   descriptor is a fixed table that names one kind of scrambling job (or one kind of setting) and holds the routines
   that store its settings and build it; a caller picks a scrambler by giving an algorithm record (the record of one
   job) a descriptor and its settings, which are stored in the record's store of settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_rc6.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

extern B_AlgorithmInfoTypeVTable bsafe_ai_rc6_V_TABLE;
extern B_AlgorithmInfoType AIT_RC6;

/* Gives the descriptor for the RC6 block scrambler. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_RC6(void **info)
{
    *info = &AIT_RC6;
    return 0;
}

/* Stores RC6's one setting, its number of rounds, which must be 20 (the only number this library supports). Out: 0; the
   wrong-settings error for any other number; or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AIT_RC6AddInfo(void *key, BsafeInfoCache *cache, unsigned int *header)
{
    unsigned int size = header[0];
    void *entry;
    int status;
    if (size != 20)
        return BE_WRONG_ALGORITHM_INFO;
    status = B_MemoryPoolAlloc(&cache->pool, &entry, 8);
    if (status != 0)
        return status;
    *(unsigned int *)entry = size;
    return B_InfoCacheAddInfo(cache, key, entry);
}
