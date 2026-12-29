// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_ExecSvrMwIdle.c */
/* CRI ADX on the PS2: running the library's own idle round.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/svm.h"

/* Runs the library's own idle round once.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxps2.c ADXM_ExecSvrMwIdle
void ADXM_ExecSvrMwIdle(void) {
    SVM_ExecSvrMwIdle();
}
