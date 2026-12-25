// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwSfdGetOutPan.c */
/* CRI Sofdec player: the sound's pan.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

extern char D_002213C8[];

/* Gives the left-right position of one channel of a movie's sound, as the sound player counts it: -15 full left, 0
   the middle, 15 full right. 0 with an error report for an invalid player. It sits in the player's table of functions
   (mwsfd_if), but no code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwSfdGetOutPan
int mwSfdGetOutPan(MwsfdPly *ply, int channel) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002213C8 /* "E1122608 mwSfdGetOutPan: handle is invalid." */);
        return 0;
    }
    return MWSFRNA_GetOutPan(ply, channel);
}
