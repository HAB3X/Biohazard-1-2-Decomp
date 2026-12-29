// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_pflt_set_rsig_q.c */
/* CRI ADX encoder: storing a 4-bit residual.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Stores the 4-bit form of the difference for sound value `i` of the block.
   adxsje_calc_rsig calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c pflt_set_rsig_q
void pflt_set_rsig_q(PredictFilt *f, int i, signed char v) {
    f->rsig_q[i] = v;
}
