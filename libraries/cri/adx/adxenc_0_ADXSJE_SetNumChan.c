// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetNumChan.c */
/* CRI ADX encoder (ADXSJE): the channels.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a channel is one track of a sound, such as the left or the right.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets how many channels the sound has.
   ADXSJE_SetConfigSfa calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_SetNumChan
void ADXSJE_SetNumChan(AdxEnc *e, int nch) {
    e->nch = nch;
}
