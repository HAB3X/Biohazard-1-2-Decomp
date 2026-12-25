// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxps2_0_ADXM_SetCbUsrVsync_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/adx_ps2.h"

/* Stores a function of the game's to run on the screen-refresh round.
   No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_SetCbUsrVsync
void ADXM_SetCbUsrVsync(SvmSvrFunc func, void *object)  {
    SVM_SetCbSvrId(1, 0, func, object);
}
