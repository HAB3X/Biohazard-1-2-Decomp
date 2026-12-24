// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfsvr_f2.c */
/* CRI Sofdec server: releasing locks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/svm.h"

/* Gives the time-keeping lock back at the end of the screen-refresh work.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_VsyncEnd
void mwsfsvr_VsyncEnd(void *obj) {
    SVM_UnlockSync();
}

/* Gives the job system's lock back.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_UnlockEtc
void mwsfsvr_UnlockEtc(void) {
    SVM_UnlockThrd();
}
