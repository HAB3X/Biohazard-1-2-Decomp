// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_UnlockEtc.c */
/* CRI Sofdec server: releasing the thread lock.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/svm.h"

/* Gives back CRI's library lock (a marker only one job can hold at a time, taken with MWSFSVM_Lock).
   mwlSfdExecDecSvrPrep and mwsfsvr_StartStream call it after starting a movie.
   Name: from Digimon World 4's decomp.
   How the games differ: File 2 also has its own copy in mwsfsvr_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_UnlockEtc
void mwsfsvr_UnlockEtc(void) {
    SVM_UnlockThrd();
}
