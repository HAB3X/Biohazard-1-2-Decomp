// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_pflt_get_rsig.c */
/* CRI ADX encoder: reading a residual.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Gives the difference worked out for sound value `i` of the block; 0 without a worker.
   adxsje_calc_rsig and adxsje_set_rsig call it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c pflt_get_rsig
short pflt_get_rsig(PredictFilt *f, int i) {
    short v;

    v = 0;
    if (f != 0) {
        v = f->rsig[i];
    }
    return v;
}
