// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_SetOutMode_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. The donor file's other parts are only declared here
   (named, without their code).
   The words these comments use are explained in libraries/README.md. */

#include "cri/adxrna.h"

/* Passes the output mode (mono, stereo and so on) on to the sound output. No code in File 1 calls it.
   Name: from Digimon World 4's decomp. */
// src: DW4 src/cri/adxt.c ADXT_SetOutMode
void ADXT_SetOutMode(int mode)  {
    ADXRNA_SetOutMode(mode);
}
