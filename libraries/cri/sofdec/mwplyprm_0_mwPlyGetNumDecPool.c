// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetNumDecPool.c */
/* CRI Sofdec player: frames decoded ahead.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

extern char D_00221250[];
extern char D_00221288[];

/* Gives how many decoded pictures are waiting to be shown. 0 with an error report for an invalid player. When the
   decoder cannot give the count, that is reported too, and the answer is whatever the count's memory held. No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumDecPool
int mwPlyGetNumDecPool(MwsfdPly *ply) {
    int num;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221250 /* "E1122621: mwPlyGetNumDecPool: handle is invalid." */);
        return 0;
    }
    if (SFD_GetNumFrm(ply->sfd, &num) != 0) {
        MWSFSVM_Error(D_00221288 /* "E1121601 mwPlyGetNumDecPool" */);
    }
    return num;
}
