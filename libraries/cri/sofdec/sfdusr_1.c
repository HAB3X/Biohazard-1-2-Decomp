// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdusr_1.c */
/* CRI Sofdec buffers: their set-up, an empty function that DW4 has as sfaoap_InitInf.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Would start the data-area part of the movie library; nothing to do.
   No C code calls it; one function still in assembly in the game calls it.
   Name: CRI's, from Monster Hunter's symbol list (Digimon World 4's decomp has the same empty bytes as sfaoap_InitInf).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c sfaoap_InitInf (the same bytes as this function, under the donor's name)
void SFBUF_Init(void) {
}
