// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_reset_iv.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_reset_iv.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_reset_iv.c
/*
 * The algorithm info type RESET_IV (AI_RESET_IV, AIT_RESET_IVAddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Hands back the descriptor for ""change the starting value"". (An algorithm is chosen in this library by passing
   one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
int AI_RESET_IV(void **info)
{
    *info = &AIT_RESET_IV;
    return 0;
}

/* Changes the starting value of a chained scrambler that is already set up, through the function its chaining rule
   registered. Out: 0, or an error when there is no chaining rule in use.
   Games: File 2 only.
   Versions: Japanese. */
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
