// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwSfdSetOutPan.c */
/* CRI Sofdec player: setting the sound's pan.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

extern char D_00221398[];

/* Sets the left-right position of one channel of a movie's sound, as the sound player counts it: -15 full left, 0 the
   middle, 15 full right. An invalid player is reported as an error. It sits in the player's table of functions
   (mwsfd_if), but no code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwSfdSetOutPan
void mwSfdSetOutPan(MwsfdPly *ply, int channel, int pan) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221398 /* "E1122607 mwSfdSetOutPan: handle is invalid." */);
        return;
    }
    MWSFRNA_SetOutPan(ply, channel, pan);
}
