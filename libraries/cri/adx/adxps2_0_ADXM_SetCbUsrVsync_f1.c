// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxps2_0_ADXM_SetCbUsrVsync_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/adx_ps2.h"

/* Registers a function of the game's to run on the screen-refresh round.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_SetCbUsrVsync
void ADXM_SetCbUsrVsync(SvmSvrFunc func, void *object)  {
    SVM_SetCbSvrId(1, 0, func, object);
}
