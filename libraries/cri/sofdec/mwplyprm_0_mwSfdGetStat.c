// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwSfdGetStat.c */
/* CRI Sofdec player: its state.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

extern char D_00221198[];

/* Gives a movie player's state: stopped, getting ready, playing, ended or failed. The game checks it every frame to
   know when a movie is over. While the player's own state is "playing", the decoder underneath decides: it may still
   be getting ready, or have failed. 0 with an error report for an invalid player.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwSfdGetStat
int mwSfdGetStat(MwsfdPly *ply) {
    int stat;
    int sfdStat;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFLIB_SetErrCode(-12);
        MWSFSVM_Error(D_00221198 /* "W2004 mwSfdGetStat: handle is invalid" */);
        return 0;
    }
    stat = ply->stat;
    if (stat == MWSFD_STAT_PLAYING) {
        sfdStat = SFD_GetHnStat(ply->sfd);
        if (sfdStat == 4 || sfdStat == 6) {
            return MWSFD_STAT_PLAYING;
        }
        return (sfdStat < 0) ? MWSFD_STAT_ERROR : MWSFD_STAT_PREP;
    }
    return stat;
}
