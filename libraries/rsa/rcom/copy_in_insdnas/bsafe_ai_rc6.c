// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_rc6.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the descriptor for RC6, a
   block scrambler RSA made (16-byte blocks). The DNAS check (Sony's disc and network check, run before File 2 goes
   online) uses this library to scramble, unscramble and check its data; the player sees only the check's progress.
   Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such
   as descriptor, block scrambler and round are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_rc6.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940

#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Hands back the descriptor for the RC6 block scrambler. A caller hands a descriptor and its settings to an
   algorithm record to pick an algorithm. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AI_RC6(void **info)
{
    *info = &AIT_RC6;
    return 0;
}

/* Stores RC6's one setting, its number of rounds (how many times each block is mixed), which must be 20; the code
   keeps it in a value it calls size. Out: 0, BE_WRONG_ALGORITHM_INFO for any other number, or an error when memory
   runs out.
   Runs during the DNAS check, when an RC6 scrambler is set up.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
