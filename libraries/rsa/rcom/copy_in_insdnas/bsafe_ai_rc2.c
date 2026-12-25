// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_rc2.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the descriptor for RC2, a
   block scrambler RSA made (8-byte blocks, a key of any length). The DNAS check (Sony's disc and network check, run
   before File 2 goes online) uses this library to scramble, unscramble and check its data; the player sees only the
   check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB
   Navigator). Words such as descriptor and block scrambler are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_rc2.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940

#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Hands back the descriptor for the RC2 block scrambler. A caller hands a descriptor and its settings to an
   algorithm record to pick an algorithm. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AI_RC2(void **info)
{
    *info = &AIT_RC2;
    return 0;
}

/* Stores RC2's one setting, its effective key size in bits (how much of the key counts), after checking it is at
   most 1,024 bits. Out: 0, BE_ALGORITHM_INFO (a bad setting) when it is larger, or an error when memory runs out.
   Runs during the DNAS check, when an RC2 scrambler is set up.
   Name: RSA's, from the RCOM source in open-bn.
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
