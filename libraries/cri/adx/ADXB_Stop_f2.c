// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > ADXB_Stop_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/TeW2R): TeW2R.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; the decoder (unpacker) turns
   packed sound data back into sound values.
   The words these comments use are explained in libraries/README.md. */

#include "cri/adxb_ob.h"

/* Stops a sound unpacker and the worker that expands its data. ADXSJD_Stop runs it when a sound player stops.
   Name: CRI's, from Monster Hunter's symbol list. */
// src: DECOMPME TeW2R.c ADXB_Stop
void ADXB_Stop(AdxbObj *adxb)  {
    ADXPD_Stop(adxb->xpd);
    adxb->stat = 0;
}
