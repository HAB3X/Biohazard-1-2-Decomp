// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_mwPlyGetNumSlFiles.c */
/* CRI Sofdec player: how many files its list holds.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

/* Gives how many files a player's queue holds. mwPlyGetSlFname calls it; no code in either game calls that.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c mwPlyGetNumSlFiles
int mwPlyGetNumSlFiles(MwsfdPly *ply) {
    return LSC_GetNumStm(ply->lsc);
}
