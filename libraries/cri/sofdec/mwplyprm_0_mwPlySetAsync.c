// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlySetAsync.c */
/* CRI Sofdec player: timing the picture.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

#define SFD_COND_SYNC_MODE 15

/* Switches a movie's time-keeping on or off. On: the pictures follow the sound, or the screen refresh in a movie
   without sound. Off: they follow nothing and play as fast as they are decoded.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetAsync
void mwPlySetAsync(MwsfdPly *ply, int on) {
    void *sfd = ply->sfd;

    if (on == 0) {
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 0);
        return;
    }
    if (ply->cre.type == 1) {
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 2);
        return;
    }
    SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 1);
}
