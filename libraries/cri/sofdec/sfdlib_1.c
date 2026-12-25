// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_1.c */
/* CRI Sofdec library: starting the player and the header parts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfd_InitModules sflib_InitSub
#include "cri/sfd_ob.h" /* Outbreak's layout */

void SFPLY_Init(void);

/* Starts the decoder's playing part (SFPLY_Init) and header part (SFHDS_Init). SFD_Init calls it when the movie library
   starts.
   Name: from Digimon World 4's decomp; the line at the top of this file builds it as sflib_InitSub, CRI's own name for
   it (Monster Hunter's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_InitModules
void sfd_InitModules(void) {
    SFPLY_Init();
    SFHDS_Init();
}
