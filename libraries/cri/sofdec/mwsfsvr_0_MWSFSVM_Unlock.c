// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_Unlock.c */
/* CRI Sofdec server: taking a lock word.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/svm.h"

/* Tries to take a simple lock (a marker only one job can hold at a time): sets the value to 1 and says whether it was
   free before. Out: 1 when the lock was free and is now taken, 0 when it was already taken. mwSfdVsync and
   MWSFSVR_DecodeServer use it so their work never runs twice at once.
   Name: from Monster Hunter's symbol table (CRI's own name); Digimon World 4's decomp and Auto Modellista's table call
   it MWSFSVM_Unlock. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_Unlock
int MWSFSVM_TestAndSet(int *flag) {
    return SVM_TestAndSet(flag);
}
