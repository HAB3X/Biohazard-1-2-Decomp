// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_gencrypt.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the descriptor for a
   scrambler whose kind is given by its name (a text such as "des") when it is set up. The DNAS check (Sony's disc
   and network check, run before File 2 goes online) uses this library to scramble, unscramble and check its data;
   the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published
   source of Sony's BB Navigator). Words such as descriptor and record are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_gencrypt.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_MemoryPoolAllocAndCopy func_006BCD80

#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Hands back the descriptor for "a scrambler named by a text when it is set up". A caller hands a descriptor and its
   settings to an algorithm record to pick an algorithm. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AI_GenericCrypt(void **info)
{
    *info = &AIT_GenericCrypt;
    return 0;
}

/* Stores the settings of a named scrambler (some bytes and their length) in the algorithm record's list of settings,
   keeping its own copy of the bytes so the caller may free theirs. Out: 0, or an error when memory runs out. Runs
   during the DNAS check, when a scrambler is set up.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AIT_GenericCryptAddInfo(void *key, BsafeInfoCache *cache, void **header)
{
    ITEM *entry;
    int status = B_MemoryPoolAlloc(&cache->pool, (void **)&entry, 8);
    if (status != 0)
        return status;
    status = B_MemoryPoolAllocAndCopy(&cache->pool, (void **)&entry->data, header[0], (unsigned int)header[1]);
    if (status != 0)
        return status;
    entry->len = (unsigned int)header[1];
    return B_InfoCacheAddInfo(cache, key, entry);
}
