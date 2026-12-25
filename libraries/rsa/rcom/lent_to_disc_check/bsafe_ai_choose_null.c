// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_choose_null.c */
/* NETDNAS.BIN and NETHTTP.BIN: the shared routines of descriptors that have no settings, from RSA's scrambling library
   (BSAFE). A descriptor is a fixed table that names one kind of scrambling job (or one kind of setting) and holds the
   routines that store its settings and build it; a caller picks a scrambler by giving an algorithm record (the record
   of one job) a descriptor and its settings, which are stored in the record's store of settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_choose_null.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"


extern B_AlgorithmInfoTypeVTable AITChooseEncryptNull_V_TABLE;

/* Builds a scrambler record that picks its implementation (way of doing the sums) when it is started, from the settings
   stored under the descriptor, when a job starts. Out: the new record; or 0 when no settings were stored or memory runs
   out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AITChooseEncryptNewHandler(void *key, BsafeAlgorithmObj *algorithm)
{
    void *found;
    if (B_InfoCacheFindInfo(&algorithm->cache, &found, key) != 0)
        return 0;
    return (int)AHChooseEncryptConstructor2(0, &algorithm->extError, key, found);
}

/* Files a descriptor that has no settings in a record's store of settings, with nothing stored under it. Out: 0, or the
   out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AITNullAddInfo(void *key, BsafeInfoCache *cache, void **header)
{
    return B_InfoCacheAddInfo(cache, key, 0);
}
