// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetInSj.c */
/* CRI ADX encoder (ADXSJE): an input stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a channel is one track of a sound, such as the left or the right; a pipe is CRI's queue of data (SJ)
   between two parts of the library, with two lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets the pipe one channel's plain sound comes from. In: `ch`, 0 or 1.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_SetInSj
void ADXSJE_SetInSj(AdxEnc *e, unsigned int ch, SfdSj *sj) {
    if (ch < 2) {
        e->sji[ch] = sj;
    }
}
