// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_Lock.c */
/* CRI Sofdec server: the thread lock.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/svm.h"

/* Takes CRI's library lock (a marker only one job can hold at a time, so two jobs never change the library's shared
   records at once). Out: always 1. mwlSfdExecDecSvrPrep and mwsfsvr_StartStream call it around starting a movie; they
   give it back with mwsfsvr_UnlockEtc.
   Name: from Auto Modellista's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_Lock
int MWSFSVM_Lock(void) {
    SVM_LockThrd();
    return 1;
}
