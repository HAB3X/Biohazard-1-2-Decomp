// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwSfdGetStat.c */
/* CRI Sofdec player: its state.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

extern char D_00221198[];

/* Gives a movie player's state: 0 stopped, 1 getting ready, 2 playing, 3 ended, 4 failed. update_movie asks it every
   frame (30 a second) through the player's table of functions, to know when a movie is over. While the player's own
   state is "playing", the decoder underneath decides: its states 4 (decoding) and 6 (decoded to the end) count as
   playing, a state below 0 as failed, any other as getting ready. An invalid player gives 0, stores error code -12
   (the player is not valid) and is reported.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
