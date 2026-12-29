// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetLpInsNsmpl.c */
/* CRI ADX encoder (ADXSJE): the samples before the loop.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   loop is a stretch of a sound that plays again and again, as music does.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets how many silent sound values go in front of the sound, so the loop starts on a block boundary. */
// src: DW4 src/cri/adxenc.c ADXSJE_SetLpInsNsmpl
void ADXSJE_SetLpInsNsmpl(AdxEnc *e, int nsmpl) {
    e->ins_nsmpl = nsmpl;
}
