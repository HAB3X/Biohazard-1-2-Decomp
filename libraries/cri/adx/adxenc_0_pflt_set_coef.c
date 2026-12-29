// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_pflt_set_coef.c */
/* CRI ADX encoder: the coefficients of the prediction filter.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets a guess-and-difference worker's two guess weights.
   pflt_calc_coef calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c pflt_set_coef
void pflt_set_coef(PredictFilt *f, short k0, short k1) {
    f->k0 = k0;
    f->k1 = k1;
}
