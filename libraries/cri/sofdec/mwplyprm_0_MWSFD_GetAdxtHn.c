// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_GetAdxtHn.c */
/* CRI Sofdec player: its sound handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

/* The ADXT handle that plays the movie's sound.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c MWSFD_GetAdxtHn
void *MWSFD_GetAdxtHn(MwsfdPly *ply) {
    return ply->adxt;
}
