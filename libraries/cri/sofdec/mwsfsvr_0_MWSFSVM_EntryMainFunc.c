// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_EntryMainFunc.c */
/* CRI Sofdec server: its main function.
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

extern int mwsfsvr_main_svr_id;

/* Hands CRI's job runner (SVM) a function to run once each time the game's main loop hands over, and remembers the
   place in the runner's list it was given, so it can be taken off later. `obj` is a value handed to the function each
   time. mwsflib_SetSvrFunc calls it when the movie library starts, before a movie.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_EntryMainFunc
void MWSFSVM_EntryMainFunc(SvmSvrFunc fn, void *obj) {
    mwsfsvr_main_svr_id = SVM_SetCbSvr(SVM_SVR_MAIN, fn, obj);
}
