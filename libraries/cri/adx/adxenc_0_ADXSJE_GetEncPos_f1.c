// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxenc_0_ADXSJE_GetEncPos_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md. */

#include "cri/adxenc.h"

/* Gives a packer's position in the sound, in sound values. */
// src: DW4 src/cri/adxenc.c ADXSJE_GetEncPos
int ADXSJE_GetEncPos(AdxEnc *e)  {
    return e->encpos;
}
