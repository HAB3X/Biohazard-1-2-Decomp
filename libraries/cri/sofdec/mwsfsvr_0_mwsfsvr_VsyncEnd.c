// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_VsyncEnd.c */
/* CRI Sofdec server: releasing the sync lock.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/svm.h"

/* Gives back the time-keeping lock (CRI's lock kind for clock work) at the end of the screen-refresh work.
   MWSFSVR_TimeServer takes it (MWSFSVM_LockSync) before each refresh tick and calls this after.
   Name: from Digimon World 4's decomp.
   How the games differ: File 2 also has its own copy in mwsfsvr_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_VsyncEnd
void mwsfsvr_VsyncEnd(void *obj) {
    SVM_UnlockSync();
}
