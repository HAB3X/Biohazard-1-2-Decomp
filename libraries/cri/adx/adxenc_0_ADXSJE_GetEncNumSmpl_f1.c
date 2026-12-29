// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxenc_0_ADXSJE_GetEncNumSmpl_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md. */

#include "cri/adxenc.h"

/* Gives a packer's position in the sound. It returns the same value as ADXSJE_GetEncPos.
   No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_GetEncNumSmpl
int ADXSJE_GetEncNumSmpl(AdxEnc *e)  {
    return e->encpos;
}
