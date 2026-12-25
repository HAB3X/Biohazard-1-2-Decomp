// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_GotoUsrIdleBdr.c */
/* CRI ADX on the PS2: waiting for the user idle thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

/* Lets the game's idle job run up to its next handover point.
   No code in either game calls it.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_GotoUsrIdleBdr
void ADXM_GotoUsrIdleBdr(void) {
    SVM_GotoSvrBorder(7);
}
