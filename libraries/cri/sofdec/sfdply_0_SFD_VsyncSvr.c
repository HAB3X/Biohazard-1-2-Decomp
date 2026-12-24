// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_VsyncSvr.c */
/* CRI Sofdec handles: starting the part.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

void sfply_ChkCondDfl(void);

/* Starts the decoder's playing part: checks that the table of starting settings is intact.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_VsyncSvr (the same bytes as this function, under the donor's name)
void SFPLY_Init(void) {
    sfply_ChkCondDfl();
}
