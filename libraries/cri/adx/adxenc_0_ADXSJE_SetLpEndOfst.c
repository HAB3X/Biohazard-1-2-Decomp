// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetLpEndOfst.c */
/* CRI ADX encoder (ADXSJE): the end of the loop.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a loop is a stretch of a sound that plays again and again, as music does.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets where the loop ends, in bytes. */
// src: DW4 src/cri/adxenc.c ADXSJE_SetLpEndOfst
void ADXSJE_SetLpEndOfst(AdxEnc *e, int ofst) {
    e->lp_eofst = ofst;
}
