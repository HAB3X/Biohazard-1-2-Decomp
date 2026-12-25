// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetNumDropFrm.c */
/* CRI Sofdec player: frames dropped.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

int mwPlyGetNumSkipDec(MwsfdPly *ply);
extern char D_00220FB8[];

/* Gives how many pictures a movie has dropped to keep time: those never decoded plus those decoded but never shown.
   0 with an error report for an invalid player. mwPlyGetPlyInf calls it, which the game asks every frame while a
   movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumDropFrm
int mwPlyGetNumDropFrm(MwsfdPly *ply) {
    int numSkipDec;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220FB8 /* "E202232: mwPlyGetNumDropFrm: handle is invalid." */);
        return 0;
    }
    numSkipDec = mwPlyGetNumSkipDec(ply);
    return numSkipDec + mwPlyGetNumSkipDisp(ply);
}

