// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_DeleteVint.c */
/* CRI Sofdec server: taking off its vertical interrupt function.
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

extern int mwsfsvr_vint_svr_id;

/* Takes the movie library's refresh-signal function off CRI's job runner (SVM). This kind runs inside the
   screen-refresh signal itself (the interrupt: the moment the TV finishes a picture, 60 times a second), so it must be
   very short; the screen-refresh kind (MWSFSVM_DeleteVfunc) runs just after, on its own thread. No code in either game
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_DeleteVint
void MWSFSVM_DeleteVint(void) {
    SVM_DelCbSvr(SVM_SVR_VINT, mwsfsvr_vint_svr_id);
}
