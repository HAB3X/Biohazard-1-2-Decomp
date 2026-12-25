// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_ecaccel.c */
/* NETDNAS.BIN and NETHTTP.BIN: the descriptor of a speed-up table for elliptic-curve sums, from RSA's scrambling
   library (BSAFE). Elliptic-curve scrambling is a family of public-key methods built on sums over points of a curve; a
   table worked out ahead can make those sums faster. A descriptor is a fixed table that names one kind of scrambling
   job (or one kind of setting) and holds the routines that store its settings and build it; a caller picks a scrambler
   by giving an algorithm record (the record of one job) a descriptor and its settings, which are stored in the record's
   store of settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_ecaccel.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"


extern unsigned char AIT_ECAcceleratorTablePointer[12];

extern B_AlgorithmInfoTypeVTable bsafe_ai_ecaccel_V_TABLE;
extern B_AlgorithmInfoType AIT_ECAcceleratorTable;

/* Gives the descriptor for a speed-up table for elliptic-curve sums. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_ECAcceleratorTable(void **info)
{
    *info = &AIT_ECAcceleratorTable;
    return 0;
}

/* Stores a speed-up table for elliptic-curve sums (a copy of its bytes and their length) in an algorithm record, unless
   one is already there, and points the record's table place at it. The record must already have that place (set up by
   its scrambler). Out: 0; the not-set error when the record has no place for the table; or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AIT_ECAcceleratorTableAddInfo(void *key, BsafeAlgorithmObj *obj, void **header)
{
    void *existing;
    ITEM **slot;
    ITEM *table;
    int status;
    status = B_InfoCacheFindInfo(&obj->cache, &existing, &AIT_ECAcceleratorTable);
    if (status == 0)
        return 0;
    status = B_InfoCacheFindInfo(&obj->cache, (void *)&slot, AIT_ECAcceleratorTablePointer);
    if (status != 0)
        return BE_ALGORITHM_NOT_SET;
    status = B_MemoryPoolAlloc(&obj->cache.pool, (void **)&table, 8);
    if (status != 0)
        return status;
    table->len = (unsigned int)header[1];
    *slot = table;
    status = B_MemoryPoolAllocAndCopy(&obj->cache.pool, (void **)&table->data, header[0], table->len);
    if (status != 0)
        return status;
    obj->flags &= ~4;
    return B_InfoCacheAddInfo(&obj->cache, key, table);
}
