// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetNumSkipDec.c */
/* CRI Sofdec player: frames not decoded.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00220FE8[];

/* Gives how many pictures were left undecoded for lack of time, not counting empty in-between pictures. 0 with an
   error report for an invalid player. mwPlyGetNumDropFrm and mwPlyGetPlyInf call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumSkipDec
int mwPlyGetNumSkipDec(MwsfdPly *ply) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220FE8 /* "E1122619: mwPlyGetNumSkipDec: handle is invalid." */);
        return 0;
    }
    SFD_GetPlyInf(mwPlyGetSfdHn(ply), &inf);
    return inf.numSkip - inf.numSkipEmptyB;
}

