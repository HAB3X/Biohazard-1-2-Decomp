// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_1.c */
/* CRI Sofdec handles: the vertical sync.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Counts one TV picture for the movie clocks (SFTIM_VbIn), so the movie knows when to show its next picture.
   Runs 60 times a second, at each TV picture (the "vertical blank", when the TV starts a new picture), from the movie
   library's v-blank job (mwSfdVsync).
   Name: CRI's, from Monster Hunter's symbol list (Digimon World 4's decomp calls the same bytes SFD_VsyncSvr).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_VsyncSvr (the same bytes as this function, under the donor's name)
void SFD_VbIn(void) {
    SFTIM_VbIn();
}
