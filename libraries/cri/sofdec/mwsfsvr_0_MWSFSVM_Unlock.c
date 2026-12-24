// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_Unlock.c */
/* CRI Sofdec server: taking a lock word.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/svm.h"

/* Despite its name, this tries to take a simple lock: it sets the value to 1. Out: 1 when the lock was free, 0 when
   it was already taken.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_Unlock
int MWSFSVM_Unlock(int *flag) {
    return SVM_TestAndSet(flag);
}
