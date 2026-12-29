// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetOutBps.c */
/* CRI ADX encoder (ADXSJE): the bits per sample.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets how many bits each packed sound value takes.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_SetOutBps
void ADXSJE_SetOutBps(AdxEnc *e, int bps) {
    e->bps = bps;
}
