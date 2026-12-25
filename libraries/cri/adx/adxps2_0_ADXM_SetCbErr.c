// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_SetCbErr.c */
/* CRI ADX on the PS2: the error function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

/* Stores the function the round-and-lock part reports errors to.
   The game calls it at start-up (set_up_files_and_sound); the movie library calls it too (mwPlyEntryErrFn).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_SetCbErr
void ADXM_SetCbErr(SvmErrFunc func, void *obj) {
    SVM_SetCbErr(func, obj);
}
