// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_cbc_iv8.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_cbc_iv8.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_cbc_iv8.c
/*
 * The algorithm info type CBC_IV8 (AI_CBC_IV8, AIT_CBC_IV8AddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Hands back the descriptor for "the usual chaining rule with an 8-byte starting value". (An algorithm is chosen in
   this library by passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Name: RCOM's own name, from its published source (bsafe_ai_cbc_iv8.c of RCOM 1.1.0), whose code has the same
   bytes. File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc
   check (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AI_CBC_IV8(void **info)
{
    *info = &AIT_CBC_IV8;
    return 0;
}

/* Copies an 8-byte starting value into an algorithm record that is already set up. Out: 0, or an error when it is
   not.
   Name: RCOM's own name, from its published source (bsafe_ai_cbc_iv8.c of RCOM 1.1.0), whose code has the same
   bytes. File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc
   check (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AIT_CBC_IV8AddInfo(void *unused, BsafeAlgorithmObj *obj, void *iv)
{
    if (!(obj->flags & 2))
        return BE_ALGORITHM_NOT_SET;
    T_memcpy((char *)obj->sub + 52, iv, 8);
    *(BsafeAlgorithmObj **)((char *)obj->sub + 48) = obj;
    return 0;
}
