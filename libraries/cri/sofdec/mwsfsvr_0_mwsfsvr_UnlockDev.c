// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_UnlockDev.c */
/* CRI Sofdec server: releasing the device lock.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define SVM_UnlockDev SVM_UnlockRsc
#include "cri/svm.h"

/* Gives back CRI's device lock (the lock kind held while a disc or file device's records change). No code in either
   game calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_UnlockDev
void mwsfsvr_UnlockDev(void) {
    SVM_UnlockDev();
}
