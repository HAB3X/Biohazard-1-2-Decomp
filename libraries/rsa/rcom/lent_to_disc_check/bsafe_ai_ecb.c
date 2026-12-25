// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_ecb.c */
/* NETDNAS.BIN and NETHTTP.BIN: the descriptor of no chaining (ECB), from RSA's scrambling library (BSAFE). With no
   chaining each block is scrambled on its own, so equal blocks come out equal. A descriptor is a fixed table that names
   one kind of scrambling job (or one kind of setting) and holds the routines that store its settings and build it; a
   caller picks a scrambler by giving an algorithm record (the record of one job) a descriptor and its settings, which
   are stored in the record's store of settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_ecb.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

static int AIT4ByteAddInfo(void *key, void *cache, const void *src);

extern B_AlgorithmInfoTypeVTable bsafe_ai_ecb_V_TABLE;
extern B_AlgorithmInfoType AIT_ECB;

/* Gives the descriptor for no chaining (each block on its own). Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_ECB(void **info)
{
    *info = &AIT_ECB;
    return 0;
}

/* Stores a 4-byte setting (a copy of it) in a record's store of settings under the descriptor given. Out: 0, or the
   out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
