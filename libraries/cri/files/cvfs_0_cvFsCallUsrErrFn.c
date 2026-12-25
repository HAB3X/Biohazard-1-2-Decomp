// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsCallUsrErrFn.c */
/* CRI file system (CVFS): calling the user's error function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

/* Hands an error message and number to the game's registered error function, if there is one. cvFsError calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsCallUsrErrFn
void cvFsCallUsrErrFn(void *obj, const char *msg, int code) {
    if (cvfs_errfn != 0) {
        cvfs_errfn(cvfs_errobj, msg, code);
    }
}
