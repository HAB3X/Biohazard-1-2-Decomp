// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_1_ADXRNA_GetOutMode.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. The donor file's other parts are only declared here
   (named, without their code).
   The words these comments use are explained in libraries/README.md. */

#include "cri/adxrna.h"

/* Would give the sound output's mode (mono, stereo and so on); always answers 0 in this version of the library.
   ADXT_GetStatPauseAll calls it.
   Name: from Digimon World 4's decomp (CRI's own name), where it also follows ADXRNA_SetOutMode. */
// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl (the same bytes as this function, under the donor's name)
int ADXRNA_GetOutMode(void) {
    return 0;
}
