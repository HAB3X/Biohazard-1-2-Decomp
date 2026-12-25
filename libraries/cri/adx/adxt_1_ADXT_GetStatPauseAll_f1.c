// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_1_ADXT_GetStatPauseAll_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define ADXRNA_GetOutMode func_0012C630
#include "cri/adxrna.h"

/* Says whether every sound player is paused. In this version it only asks the sound output's ADXRNA_GetOutMode (a
   function that always answers 0), so the answer is always 0: not paused. No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetOutMode (the same bytes: a function that only calls another)
int ADXT_GetStatPauseAll(void)  {
    return ADXRNA_GetOutMode();
}
