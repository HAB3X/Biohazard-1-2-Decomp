// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdsvm_1.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdsvm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define fn_800599E4 SVM_LockRsc
#include "cri/mwply_2.h"

extern void fn_800599E4(void);

/* Takes CRI's library lock of the "resource" kind (kind 4). It is a separate lock from MWSFSVM_LockVar's: both call
   the donor's fn_800599E4, but the #define at the top of each file points it at a different lock (SVM_LockRsc here,
   SVM_LockVar there). Out: 1. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34CC8 (the same bytes as this function, under the donor's name)
int MWSFSVM_LockRsc(void) {
    fn_800599E4();
    return 1;
}
