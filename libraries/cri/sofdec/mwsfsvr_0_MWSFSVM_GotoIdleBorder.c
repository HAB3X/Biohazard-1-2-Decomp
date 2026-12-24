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

/* Waits until the idle job, which does the decoding, is between two pieces of work.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_GotoIdleBorder
void MWSFSVM_GotoIdleBorder(void) {
    SVM_GotoSvrBorder(SVM_SVR_MWIDLE);
}
