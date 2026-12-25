// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_ExecSvrAll.c */
/* CRI ADX on the PS2: every server at once.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

/* Runs five of the library's rounds once, one after another: the two screen-refresh rounds, the main round and the
   two idle rounds. The file round is not among them. Out: 0.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_ExecSvrAll
int ADXM_ExecSvrAll(void) {
    SVM_ExecSvrUsrVsync();
    SVM_ExecSvrVsync();
    SVM_ExecSvrMain();
    SVM_ExecSvrMwIdle();
    SVM_ExecSvrUsrIdle();
    return 0;
}
