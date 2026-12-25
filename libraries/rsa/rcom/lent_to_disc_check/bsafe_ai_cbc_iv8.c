// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_cbc_iv8.c */
/* NETDNAS.BIN and NETHTTP.BIN: the descriptor of the CBC chaining rule with an 8-byte starting value, from RSA's
   scrambling library (BSAFE). CBC mixes each block with the scrambled block before it, and the first with the starting
   value (a made-up block the caller gives). A descriptor is a fixed table that names one kind of scrambling job (or one
   kind of setting) and holds the routines that store its settings and build it; a caller picks a scrambler by giving an
   algorithm record (the record of one job) a descriptor and its settings, which are stored in the record's store of
   settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_cbc_iv8.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

extern B_AlgorithmInfoTypeVTable bsafe_ai_cbc_iv8_V_TABLE;
extern B_AlgorithmInfoType AIT_CBC_IV8;

/* Gives the descriptor for the CBC chaining rule with an 8-byte starting value. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_CBC_IV8(void **info)
{
    *info = &AIT_CBC_IV8;
    return 0;
}

/* Copies an 8-byte starting value straight into an algorithm record whose scrambler is already set (into its working
   record, 52 bytes in, with a note of the record 48 bytes in). Out: 0, or the not-set error when the record has no
   scrambler yet.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AIT_CBC_IV8AddInfo(void *unused, BsafeAlgorithmObj *obj, void *iv)
{
    if (!(obj->flags & 2))
        return BE_ALGORITHM_NOT_SET;
    T_memcpy((char *)obj->sub + 52, iv, 8);
    *(BsafeAlgorithmObj **)((char *)obj->sub + 48) = obj;
    return 0;
}
