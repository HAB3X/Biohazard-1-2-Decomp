// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_ecaccel.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the descriptor for a
   ready-made speed-up table for elliptic-curve sums (a kind of key maths other than RSA). The DNAS check (Sony's
   disc and network check, run before File 2 goes online) uses this library to scramble, unscramble and check its
   data; the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the
   published source of Sony's BB Navigator). Words such as descriptor and record are explained in
   libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_ecaccel.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_MemoryPoolAllocAndCopy func_006BCD80

#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

extern unsigned char AIT_ECAcceleratorTablePointer[12];

/* Hands back the descriptor for "a speed-up table for elliptic-curve sums". A caller hands a descriptor and its
   settings to an algorithm record to pick an algorithm. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AI_ECAcceleratorTable(void **info)
{
    *info = &AIT_ECAcceleratorTable;
    return 0;
}

/* Stores a speed-up table (bytes and a length) in an algorithm record that is waiting for one. In: the descriptor,
   the record, and the table's bytes and length. Out: 0 (also when a table is already there), BE_ALGORITHM_NOT_SET
   when the record's algorithm has no place for a table, or an error when memory runs out. Runs during the DNAS
   check, when a scrambler that takes such a table is set up.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AIT_ECAcceleratorTableAddInfo(void *key, BsafeAlgorithmObj *obj, void **header)
{
    void *existing;
    ITEM **slot;
    ITEM *table;
    int status;
    /* A table already stored: nothing to do. */
    status = B_InfoCacheFindInfo(&obj->cache, &existing, &AIT_ECAcceleratorTable);
    if (status == 0)
        return 0;
    /* Find the place the algorithm left for the table; none: the record does not take one. */
    status = B_InfoCacheFindInfo(&obj->cache, (void *)&slot, AIT_ECAcceleratorTablePointer);
    if (status != 0)
        return BE_ALGORITHM_NOT_SET;
    /* Make the 8-byte entry (where the bytes are, how many) and put it in that place. */
    status = B_MemoryPoolAlloc(&obj->cache.pool, (void **)&table, 8);
    if (status != 0)
        return status;
    table->len = (unsigned int)header[1];
    *slot = table;
    /* Keep the record's own copy of the table's bytes. */
    status = B_MemoryPoolAllocAndCopy(&obj->cache.pool, (void **)&table->data, header[0], table->len);
    if (status != 0)
        return status;
    /* Take away the record's mark 4 ("a speed-up table may still be given"), then note the table in its list of
       settings. */
    obj->flags &= ~4;
    return B_InfoCacheAddInfo(&obj->cache, key, table);
}
