// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_pflt_calc_coef.c */
/* CRI ADX encoder: the coefficients of both filters.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"
#include "cri/adxdcd.h"

void iirflt_set_coef(IirFilt *p, short k0, short k1);
void pflt_set_coef(PredictFilt *f, short k0, short k1);

/* Works out the guess weights from the frequency setting and the sampling rate, and gives them to a
   guess-and-difference worker and its rebuild worker.
   adxsje_encode_prep calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c pflt_calc_coef
void pflt_calc_coef(PredictFilt *f, int cof, int sfreq) {
    short k0;
    short k1;

    ADX_GetCoefficient((short)cof, sfreq, &k0, &k1); /* the header has 16 bits for the cutoff */
    pflt_set_coef(f, k0, k1);
    iirflt_set_coef(f->iflt, k0, k1);
}
