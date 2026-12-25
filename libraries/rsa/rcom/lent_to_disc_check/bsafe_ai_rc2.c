// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_rc2.c */
/* NETDNAS.BIN and NETHTTP.BIN: the descriptor of the RC2 block scrambler, from RSA's scrambling library (BSAFE). RC2 is
   one of RSA's block scramblers; it scrambles 8-byte blocks, and its effective key size (in bits, up to 1,024) sets how
   strong it is. A descriptor is a fixed table that names one kind of scrambling job (or one kind of setting) and holds
   the routines that store its settings and build it; a caller picks a scrambler by giving an algorithm record (the
   record of one job) a descriptor and its settings, which are stored in the record's store of settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_rc2.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

extern B_AlgorithmInfoTypeVTable bsafe_ai_rc2_V_TABLE;
extern B_AlgorithmInfoType AIT_RC2;

/* Gives the descriptor for the RC2 block scrambler. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_RC2(void **info)
{
    *info = &AIT_RC2;
    return 0;
}

/* Stores RC2's one setting, its effective key size in bits, after checking it is 1,024 or less. Out: 0; the
   bad-settings error for a larger size; or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
