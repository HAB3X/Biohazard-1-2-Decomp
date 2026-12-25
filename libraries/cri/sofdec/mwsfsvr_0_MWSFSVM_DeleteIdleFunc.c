// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_DeleteIdleFunc.c */
/* CRI Sofdec server: taking off its idle function.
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

extern int mwsfsvr_mwidle_svr_id;

/* Takes the movie library's spare-time function off CRI's job runner (SVM: it calls each registered function at its set
   time; this kind runs on a low-priority thread whenever the game has nothing else to do). mwPlyFinishSfdFx calls it
   when the movie library shuts down, after a movie.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_DeleteIdleFunc
void MWSFSVM_DeleteIdleFunc(void) {
    SVM_DelCbSvr(SVM_SVR_MWIDLE, mwsfsvr_mwidle_svr_id);
}
