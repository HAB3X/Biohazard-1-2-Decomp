// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_GetEncDtLen.c */
/* CRI ADX encoder (ADXSJE): the size of the encoded data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Gives how many bytes of ADX a packer has written so far. */
// src: DW4 src/cri/adxenc.c ADXSJE_GetEncDtLen
int ADXSJE_GetEncDtLen(AdxEnc *e) {
    return e->total_encdtlen;
}
