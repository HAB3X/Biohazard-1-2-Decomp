// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetSfreq.c */
/* CRI ADX encoder (ADXSJE): the sample rate.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets the sampling rate written into the header.
   ADXSJE_SetConfigSfa calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_SetSfreq
void ADXSJE_SetSfreq(AdxEnc *e, int sfreq) {
    e->sfreq = sfreq;
}
