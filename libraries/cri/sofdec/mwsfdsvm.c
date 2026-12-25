// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdsvm.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdsvm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define fn_800597F4 SVM_UnlockVar
#define fn_800599E4 SVM_LockVar
#include "cri/mwply_2.h"

extern void fn_800597F4(void);
extern void fn_800599E4(void);

/* Takes CRI's library lock for changing shared values (SVM_LockVar), so no other job changes the movie library's
   shared values at the same time. (A lock lets only one job at a time into a piece of work; the others wait.) Out: 1.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34CC8 (the same bytes as this function, under the donor's name)
int MWSFSVM_LockVar(void) {
    fn_800599E4();
    return 1;
}

/* Gives back the shared-values lock MWSFSVM_LockVar took (SVM_UnlockVar). `state` is not used. No code in either game
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34CA8 (the same bytes as this function, under the donor's name)
void MWSFSVM_UnlockVar(int state) {
    fn_800597F4();
}

void SVM_LockSync(void);

/* Takes CRI's library lock of the "sync" kind (SVM_LockSync), so the movie's clock is not read while another job
   changes it. Out: 1. MWSFSVR_TimeServer calls it at each screen-refresh tick, before it moves the movie clock on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in mwsfdsvm_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34C84 (the same bytes as this function, under the donor's name)
int MWSFSVM_LockSync(void) {
    SVM_LockSync();
    return 1;
}
