// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_mwPlySetLpFlg.c */
/* CRI Sofdec player: the loop switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

extern char D_00221E50[];

/* Sets whether each file goes back to the end of the queue when done, so the queue repeats for ever (1 on, 0 off). An
   invalid player is reported as an error. The game's movie code calls it before each movie starts: 0 for movies that
   play once (the opening, title, ending and others), 1 for the looping menu movies.
   Name: from the game's own text ("mwPlySetLpFlg: handle is invalid").
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c mwPlySetLpFlg
void mwPlySetLpFlg(MwsfdPly *ply, int loop) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221E50 /* "E1122641: mwPlySetLpFlg: handle is invalid." */);
        return;
    }
    LSC_SetLpFlg(ply->lsc, loop);
}
