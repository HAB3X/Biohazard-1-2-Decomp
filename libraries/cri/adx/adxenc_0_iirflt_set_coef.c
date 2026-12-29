// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_iirflt_set_coef.c */
/* CRI ADX encoder: the coefficients of the decoding filter.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets a rebuild worker's two guess weights.
   pflt_calc_coef calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c iirflt_set_coef
void iirflt_set_coef(IirFilt *p, short k0, short k1) {
    p->k0 = k0;
    p->k1 = k1;
}
