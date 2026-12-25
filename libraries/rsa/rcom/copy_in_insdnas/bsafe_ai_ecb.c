// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_ecb.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the descriptor for the "no
   chaining" rule (ECB: each block of data is scrambled on its own). The DNAS check (Sony's disc and network check,
   run before File 2 goes online) uses this library to scramble, unscramble and check its data; the player sees only
   the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB
   Navigator). Words such as descriptor, block and chaining rule are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_ecb.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940

#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Hands back the descriptor for the "no chaining" rule (each block on its own). A caller hands a descriptor and its
   settings to an algorithm record to pick an algorithm. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AI_ECB(void **info)
{
    *info = &AIT_ECB;
    return 0;
}

/* Stores a setting of 4 bytes (for the "no chaining" rule, its block size) in an algorithm record's list of
   settings, under its descriptor. Out: 0, or an error when memory runs out. Runs during the DNAS check, when a
   scrambler is set up.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
