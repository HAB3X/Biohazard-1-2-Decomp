// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFD_SetSeekPosTbl.c */
/* CRI Sofdec seeking (SFSEE): the table of positions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Gives the jump record a game-supplied table of file places (posTable), for looking times up. Out: 0. An invalid
   decoder record is reported as CRI's error 0xFF000152.
   Nothing in either game calls it; neither game starts a movie part-way.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_SetSeekPosTbl
int SFD_SetSeekPosTbl(SfdPly *h, int value) {
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000152);
    }
    h->see.rec->posTable = value;
    return 0;
}
