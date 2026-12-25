// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_reset_iv.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_reset_iv.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_reset_iv.c
/*
 * The algorithm info type RESET_IV (AI_RESET_IV, AIT_RESET_IVAddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"


extern unsigned char AIT_INIT_VECTOR[12];

extern B_AlgorithmInfoTypeVTable bsafe_ai_reset_iv_V_TABLE;
extern B_AlgorithmInfoType AIT_RESET_IV;

/* Hands back the descriptor for "change the starting value". A descriptor is a small record that names one kind of
   setting; the library picks an algorithm or a setting when a caller passes it one. The starting value is the block
   that a chained scrambler mixes into the first block of data. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_RESET_IV(void **info)
{
    *info = &AIT_RESET_IV;
    return 0;
}

/* Changes the starting value of a chained scrambler (one that mixes each block with the one before it) that is already
   set up. It finds the routine the chaining rule stored for this and calls it. Out: 0 when it worked; an error when no
   chaining rule is in use; the lookup's error when the rule stored no routine; otherwise the routine's own answer.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AIT_RESET_IVAddInfo(void *unused, BsafeAlgorithmObj *obj, void *iv)
{
    AitInitVectorEntry *found;
    int status;
    if (!(obj->flags & 8))
        return BE_ALGORITHM_NOT_SET;
    status = B_InfoCacheFindInfo(&obj->cache, &found, AIT_INIT_VECTOR);
    if (status != 0)
        return status;
    return found->reInitIV(obj->sub, found->params, iv);
}
