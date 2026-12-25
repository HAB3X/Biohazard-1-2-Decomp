// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > a_modular_ops.c */
/* NETDNAS.BIN and NETHTTP.BIN: choosing the big-number sums the scramblers use, from RSA's scrambling library (BSAFE).
   A big number is one too long for the processor, kept as a row of pieces. The power sum raises a number to a power and
   keeps only the remainder after dividing by the modulus (the sum RSA is built on).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/a_modular_ops.c

#include "rcom/cmp.h"
#include "rcom/alg.h"

/* Fills in a table of the seven big-number sums the scramblers use: the power sum, its two faster forms for private
   keys (CMP_ModExpCRT and CMP_ModExpMultiPrimeCRT), the inverse (the number that undoes a multiply, with remainders),
   the remainder, the greatest common divisor, and multiply-with-remainder. Each place takes the routine the caller
   gives or, when none is given, the library's own.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
