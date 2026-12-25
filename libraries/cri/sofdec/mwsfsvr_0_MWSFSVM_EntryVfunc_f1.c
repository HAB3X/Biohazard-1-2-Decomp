// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_EntryVfunc_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/svm.h"

enum {
    SVM_SVR_VINT = 0,
    SVM_SVR_VSYNC = 2,
    SVM_SVR_MAIN = 5,
    SVM_SVR_MWIDLE = 6
};

extern int mwsfsvr_vsync_svr_id;

/* Hands CRI's job runner (SVM) a function to run after each screen refresh (60 times a second), and remembers the place
   in the runner's list it was given, so it can be taken off later. `obj` is a value handed to the function each time.
   No code in File 1 calls it (MWSFSVM_EntryIdVfunc, which picks the place, is used instead).
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_EntryVfunc
void MWSFSVM_EntryVfunc(SvmSvrFunc fn, void *obj)  {
    mwsfsvr_vsync_svr_id = SVM_SetCbSvr(SVM_SVR_VSYNC, fn, obj);
}
