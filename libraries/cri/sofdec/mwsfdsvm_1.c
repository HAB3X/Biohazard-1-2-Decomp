// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdsvm_1.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdsvm.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/mwply_2.h"

extern void SVM_LockRsc(void);

/* Takes CRI's library lock of the "resource" kind (kind 4), a separate lock from MWSFSVM_LockVar's. Out: 1. No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34CC8 (the same bytes as this function, under the donor's name)
int MWSFSVM_LockRsc(void) {
    SVM_LockRsc();
    return 1;
}
