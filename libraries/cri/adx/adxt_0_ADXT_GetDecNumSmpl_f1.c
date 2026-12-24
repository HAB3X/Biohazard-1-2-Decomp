// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_GetDecNumSmpl_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); the
   decoder (unpacker) turns packed sound data back into sound values; the sound player (ADXT) plays one sound from its
   start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/adxrna.h"

extern char E02080818_ADXT_GetDecNumSmpl_parameter_error[];

/* Gives how many sound values a sound player has unpacked so far; -1 with an error report when no player is given.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetDecNumSmpl
int ADXT_GetDecNumSmpl(AdxtObj *adxt)  {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080818_ADXT_GetDecNumSmpl_parameter_error);
        return -1;
    }
    return ADXSJD_GetDecNumSmpl(adxt->sjd);
}
