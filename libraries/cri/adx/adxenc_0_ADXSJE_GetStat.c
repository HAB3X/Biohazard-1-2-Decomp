// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_GetStat.c */
/* CRI ADX encoder (ADXSJE): its state.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Gives a packer's state: stopped, getting ready, packing or finished. */
// src: DW4 src/cri/adxenc.c ADXSJE_GetStat
int ADXSJE_GetStat(AdxEnc *e) {
    return e->stat;
}
