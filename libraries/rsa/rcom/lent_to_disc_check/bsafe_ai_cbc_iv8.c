// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_cbc_iv8.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_cbc_iv8.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_cbc_iv8.c
/*
 * The algorithm info type CBC_IV8 (AI_CBC_IV8, AIT_CBC_IV8AddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

extern B_AlgorithmInfoTypeVTable bsafe_ai_cbc_iv8_V_TABLE;
extern B_AlgorithmInfoType AIT_CBC_IV8;

/* Hands back the descriptor for "the usual chaining rule with an 8-byte starting value". (An algorithm is chosen in
   this library by passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_CBC_IV8(void **info)
{
    *info = &AIT_CBC_IV8;
    return 0;
}

/* Copies an 8-byte starting value into an algorithm record that is already set up. Out: 0, or an error when it is
   not.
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
