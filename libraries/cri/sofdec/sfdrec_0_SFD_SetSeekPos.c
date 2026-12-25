// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFD_SetSeekPos.c */
/* CRI Sofdec seeking (SFSEE): the position the data starts at.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Stores in the jump record the place in the file, in bytes from its start, that the next data will begin at. An
   invalid decoder record is reported as CRI's error 0xFF00015C.
   Nothing in either game calls it; neither game starts a movie part-way.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_SetSeekPos
void SFD_SetSeekPos(void *sfd, int offset) {
    SfdPly *hn = sfd;
    SfdRec *record;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, 0xFF00015C);
        return;
    }
    record = hn->see.rec;
    if (record != 0) {
        record->seekpos = offset;
    }
}
