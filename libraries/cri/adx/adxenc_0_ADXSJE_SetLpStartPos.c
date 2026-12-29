// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetLpStartPos.c */
/* CRI ADX encoder (ADXSJE): the start of the loop.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   loop is a stretch of a sound that plays again and again, as music does.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets the sound value the loop starts at. */
// src: DW4 src/cri/adxenc.c ADXSJE_SetLpStartPos
void ADXSJE_SetLpStartPos(AdxEnc *e, int pos) {
    e->lp_spos = pos;
}
