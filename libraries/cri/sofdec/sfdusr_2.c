// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdusr_2.c */
/* CRI Sofdec buffers: closing them, an empty function that DW4 has as sfaoap_InitInf.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Would shut the data-area part of the movie library down; nothing to do.
   Runs when the game shuts the movie library down (SFD_Finish).
   Name: CRI's, from Monster Hunter's symbol list (Digimon World 4's decomp has the same empty bytes as sfaoap_InitInf).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c sfaoap_InitInf (the same bytes as this function, under the donor's name)
void SFBUF_Finish(void *work) {
}
