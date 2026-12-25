// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_GetLscHn.c */
/* CRI Sofdec player: its list of files to play.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

/* Gives a movie player's file queue, used to play files end to end with no gap (CRI's LSC). No code in either game
   calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c MWSFD_GetLscHn
struct LscObj *MWSFD_GetLscHn(MwsfdPly *ply) {
    return ply->lsc;
}
