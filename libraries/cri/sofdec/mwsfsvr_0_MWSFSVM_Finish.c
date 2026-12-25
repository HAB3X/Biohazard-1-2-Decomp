// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_Finish.c */
/* CRI Sofdec server: ending the server manager.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/svm.h"

/* Shuts CRI's job runner (SVM: the part that runs the library's registered functions at their set times and holds its
   locks) down. mwPlyFinishSfdFx calls it when the movie library shuts down, after a movie.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_Finish
void MWSFSVM_Finish(void) {
    SVM_Finish();
}
