// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_Init.c */
/* CRI Sofdec server: starting the server manager.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/svm.h"

extern int mwsfsvr_vint_svr_id;
extern int mwsfsvr_vsync_svr_id;
extern int mwsfsvr_mwidle_svr_id;
extern int mwsfsvr_main_svr_id;

/* Starts the job system's round-and-lock part, with none of the movie library's functions registered yet.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_Init
void MWSFSVM_Init(void) {
    SVM_Init();
    mwsfsvr_vint_svr_id = 0;
    mwsfsvr_vsync_svr_id = 0;
    mwsfsvr_mwidle_svr_id = 0;
    mwsfsvr_main_svr_id = 0;
}
