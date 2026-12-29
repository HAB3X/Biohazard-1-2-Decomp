// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_pflt_set_delay.c */
/* CRI ADX encoder: the history of the prediction filter.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets a guess-and-difference worker's last two values, the newest first.
   adxsje_calc_rsig calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c pflt_set_delay
void pflt_set_delay(PredictFilt *f, short h0, short h1) {
    f->d0 = h0;
    f->d1 = h1;
}
