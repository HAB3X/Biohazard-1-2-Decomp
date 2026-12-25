// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetSfdHn.c */
/* CRI Sofdec player: its Sofdec handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

extern char D_00220F58[];

/* Gives the movie decoder record inside a movie player. 0 with an error report for an invalid player. Many movie
   player functions use it, such as mwPlyGetPlyInf and mwPlySetSpeed.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetSfdHn
void *mwPlyGetSfdHn(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220F58 /* "E1122640: mwPlyGetSfdHn: handle is invalid." */);
        return 0;
    }
    return ply->sfd;
}

