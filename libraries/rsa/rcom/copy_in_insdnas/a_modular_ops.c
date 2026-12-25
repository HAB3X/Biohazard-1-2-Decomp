// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > a_modular_ops.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (a_modular_ops.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/a_modular_ops.c
/*
 * A_SetModularOperations: a helper of the BSAFE algae layer (A_*).
 */

#include "rcom/cmp.h"
#include "rcom/alg.h"

/* Fills in a table of the seven big-number sums the scramblers use (the power sum and its faster forms, inverse,
   remainder, common divisor, multiply). Each place takes the function the caller gives or, when none is given, the
   library's own.
   Name: RCOM's own name, from its published source (a_modular_ops.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void A_SetModularOperations(AModOpFn *ops, AModOpFn modExp, AModOpFn modExpCRT,
                            AModOpFn modExpMultiPrimeCRT, AModOpFn modInvert,
                            AModOpFn modularReduce, AModOpFn computeGCD,
                            AModOpFn modMultiply)
{
    if (modExp != 0)
        ops[0] = modExp;
    else
        ops[0] = CMP_ModExp;
    if (modExpCRT != 0)
        ops[1] = modExpCRT;
    else
        ops[1] = CMP_ModExpCRT;
    if (modExpMultiPrimeCRT != 0)
        ops[2] = modExpMultiPrimeCRT;
    else
        ops[2] = CMP_ModExpMultiPrimeCRT;
    if (modInvert != 0)
        ops[3] = modInvert;
    else
        ops[3] = CMP_ModInvert;
    if (modularReduce != 0)
        ops[4] = modularReduce;
    else
        ops[4] = CMP_ModularReduce;
    if (computeGCD != 0)
        ops[5] = computeGCD;
    else
        ops[5] = CMP_ComputeGCD;
    if (modMultiply != 0)
        ops[6] = modMultiply;
    else
        ops[6] = CMP_ModMultiply;
}
