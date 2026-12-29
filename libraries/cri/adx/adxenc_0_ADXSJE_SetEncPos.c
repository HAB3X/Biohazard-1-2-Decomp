// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetEncPos.c */
/* CRI ADX encoder (ADXSJE): the position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets a packer's position in the sound. */
// src: DW4 src/cri/adxenc.c ADXSJE_SetEncPos
void ADXSJE_SetEncPos(AdxEnc *e, int pos) {
    e->encpos = pos;
}
