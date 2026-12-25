// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_SetCond.c */
/* CRI Sofdec player: setting a Sofdec condition.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

/* Sets one numbered setting of a movie player's decoder; with no player (0), the library-wide default.
   mwsflib_SetDefCond calls it when the movie library starts, and mwPlySetLimitTime uses it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c MWSFD_SetCond
void MWSFD_SetCond(MwsfdPly *ply, int param, int value) {
    void *sfd = 0;

    if (ply != 0) {
        sfd = ply->sfd;
    }
    SFD_SetCond(sfd, param, value);
}
