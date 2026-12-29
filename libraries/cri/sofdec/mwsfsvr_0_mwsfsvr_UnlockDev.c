// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_UnlockDev.c */
/* CRI Sofdec server: releasing the resource lock.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/svm.h"

/* Gives back CRI's resource lock, the one MWSFSVM_LockRsc takes. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name); Digimon World 4's decomp calls it mwsfsvr_UnlockDev. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_UnlockDev
void MWSFSVM_UnlockRsc(void) {
    SVM_UnlockRsc();
}
