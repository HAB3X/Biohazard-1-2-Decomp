// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_GetAdxtHn.c */
/* CRI Sofdec player: its sound handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

/* Gives the sound player (CRI's ADX player, ADXT) that plays a movie's sound track. mwPlyGetAdxtHn calls it once it
   has checked the player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c MWSFD_GetAdxtHn
void *MWSFD_GetAdxtHn(MwsfdPly *ply) {
    return ply->adxt;
}
