// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_choose_null.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the two shared functions
   of the descriptors that need no settings of their own. The DNAS check (Sony's disc and network check, run before
   File 2 goes online) uses this library to scramble, unscramble and check its data; the player sees only the check's
   progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator).
   Words such as descriptor, function table and record are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_choose_null.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940

#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"

/* Builds the scrambler for a descriptor whose scrambler is picked when it starts (from a list of allowed versions),
   from the settings stored in the algorithm record under that descriptor. In: the descriptor and the algorithm
   record. Out: the new scrambler's record, or 0 when no settings are stored. Runs during the DNAS check, when a
   scrambler is set up.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AITChooseEncryptNewHandler(void *key, BsafeAlgorithmObj *algorithm)
{
    void *found;
    if (B_InfoCacheFindInfo(&algorithm->cache, &found, key) != 0)
        return 0;
    return (int)AHChooseEncryptConstructor2(0, &algorithm->extError, key, found);
}

/* Notes a descriptor that has no settings in the algorithm record's list of settings (stored with an empty entry),
   so later steps find it. Out: 0, or an error when memory runs out. Runs during the DNAS check, when a scrambler is
   set up.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AITNullAddInfo(void *key, BsafeInfoCache *cache, void **header)
{
    return B_InfoCacheAddInfo(cache, key, 0);
}
