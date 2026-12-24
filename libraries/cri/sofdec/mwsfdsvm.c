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

/* Takes the lock that guards the movie library's shared values. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34CC8 (the same bytes as this function, under the donor's name)
int MWSFSVM_LockVar(void) {
    fn_800599E4();
    return 1;
}

/* Gives the lock that guards the movie library's shared values back.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34CA8 (the same bytes as this function, under the donor's name)
void MWSFSVM_UnlockVar(int state) {
    fn_800597F4();
}

void SVM_LockSync(void);

/* Takes the job system's lock around time-keeping. Out: 1.
   Games: Both games; File 2 also has its own copy in mwsfdsvm_f2.c.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34CA8 (the same bytes as this function, under the donor's name)
int MWSFSVM_LockSync(void) {
    SVM_LockSync();
    return 1;
}
