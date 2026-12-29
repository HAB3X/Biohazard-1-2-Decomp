// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetOutSj.c */
/* CRI ADX encoder (ADXSJE): the output stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a pipe is CRI's queue of data (SJ)
   between two parts of the library, with two lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets the pipe the packed ADX goes to.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_SetOutSj
void ADXSJE_SetOutSj(AdxEnc *e, SfdSj *sj) {
    e->sjo = sj;
}
