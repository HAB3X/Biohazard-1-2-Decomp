// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_reset_iv.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the descriptor that
   changes the starting value of a chained scrambler already set up. The DNAS check (Sony's disc and network check,
   run before File 2 goes online) uses this library to scramble, unscramble and check its data; the player sees only
   the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB
   Navigator). Words such as descriptor, chaining rule and starting value are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_reset_iv.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Hands back the descriptor for "change the starting value". A caller hands a descriptor and its settings to an
   algorithm record to pick an algorithm. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AI_RESET_IV(void **info)
{
    *info = &AIT_RESET_IV;
    return 0;
}

/* Gives a chained scrambler that is already set up a new starting value. The chaining rule (such as CBC) left a
   "change the starting value" function in the record's settings when it was set up; this calls it with the new
   value. Out: 0, BE_ALGORITHM_NOT_SET when the record has no chaining rule, or the rule's own answer. Runs during
   the DNAS check, when a caller sends a new message with the same key.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AIT_RESET_IVAddInfo(void *unused, BsafeAlgorithmObj *obj, void *iv)
{
    AitInitVectorEntry *found;
    int status;
    /* Mark 8 is set when a chained scrambler was stored in the record (bsafe_ai.c); without it there is nothing to
       change. */
    if (!(obj->flags & 8))
        return BE_ALGORITHM_NOT_SET;
    status = B_InfoCacheFindInfo(&obj->cache, &found, AIT_INIT_VECTOR);
    if (status != 0)
        return status;
    return found->reInitIV(obj->sub, found->params, iv);
}
