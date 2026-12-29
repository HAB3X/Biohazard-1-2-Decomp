// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetNumLoop.c */
/* CRI ADX encoder (ADXSJE): the number of loops.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on); a loop is a stretch of a sound that plays again and again, as music does.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets how many loops the header lists. */
// src: DW4 src/cri/adxenc.c ADXSJE_SetNumLoop
void ADXSJE_SetNumLoop(AdxEnc *e, int nloop) {
    e->nloop = nloop;
}
