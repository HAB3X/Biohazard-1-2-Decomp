// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_GotoIdleBorder.c */
/* CRI Sofdec server: waiting for the idle server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/svm.h"

enum {
    SVM_SVR_VINT = 0,
    SVM_SVR_VSYNC = 2,
    SVM_SVR_MAIN = 5,
    SVM_SVR_MWIDLE = 6
};

/* Waits until the spare-time job (the low-priority thread that does the movie decoding) has finished its current piece
   of work, so the caller can change things that job uses. MWSST_Destroy and mwlSfdSleepDecSvr call it before they free
   or pause a movie's parts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_GotoIdleBorder
void MWSFSVM_GotoIdleBorder(void) {
    SVM_GotoSvrBorder(SVM_SVR_MWIDLE);
}
