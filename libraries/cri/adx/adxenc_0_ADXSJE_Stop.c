// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_Stop.c */
/* CRI ADX encoder (ADXSJE): ending the sound.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Tells a packer the sound has ended; its next round writes the end block. */
// src: DW4 src/cri/adxenc.c ADXSJE_Stop
void ADXSJE_Stop(AdxEnc *e) {
    e->endflag = 1;
}
