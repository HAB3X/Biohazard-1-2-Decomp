// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetTotalNumSmpl.c */
/* CRI ADX encoder (ADXSJE): the sample count.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   header is the short description at the front of a sound file (its rate, channels, loop points and so on).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets how many sound values to pack, for the packer and for the header. */
// src: DW4 src/cri/adxenc.c ADXSJE_SetTotalNumSmpl
void ADXSJE_SetTotalNumSmpl(AdxEnc *e, int nsmpl) {
    e->total_nsmpl = nsmpl;
    e->encd_nsmpl = nsmpl;
}
