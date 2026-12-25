// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_gencrypt.c */
/* NETDNAS.BIN and NETHTTP.BIN: the descriptor of a scrambler named when the program runs, from RSA's scrambling library
   (BSAFE). A descriptor is a fixed table that names one kind of scrambling job (or one kind of setting) and holds the
   routines that store its settings and build it; a caller picks a scrambler by giving an algorithm record (the record
   of one job) a descriptor and its settings, which are stored in the record's store of settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_gencrypt.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"


extern B_AlgorithmInfoTypeVTable bsafe_ai_gencrypt_V_TABLE;
extern B_AlgorithmInfoType AIT_GenericCrypt;

/* Gives the descriptor for a scrambler named when the program runs (its setting names it). Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_GenericCrypt(void **info)
{
    *info = &AIT_GenericCrypt;
    return 0;
}

/* Stores a setting made of bytes and a length (a copy of the bytes) in a record's store of settings under the
   descriptor given. Out: 0, or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
