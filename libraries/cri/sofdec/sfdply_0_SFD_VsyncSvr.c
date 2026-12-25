// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_VsyncSvr.c */
/* CRI Sofdec handles: starting the part.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

void sfply_ChkCondDfl(void);

/* Starts the decoder's playing part: checks that the table of starting settings has not been overwritten
   (sfply_ChkCondDfl). sfd_InitModules calls it when the movie library starts. Digimon World 4's decomp has the same
   bytes under the name SFD_VsyncSvr, a name no game's symbol table has; this one's call shows a start-up step.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_VsyncSvr (the same bytes as this function, under the donor's name)
void SFPLY_Init(void) {
    sfply_ChkCondDfl();
}
