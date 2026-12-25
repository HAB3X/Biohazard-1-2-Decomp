// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFD_SetTotTime.c */
/* CRI Sofdec seeking (SFSEE): the length of the movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfsee_UpdateEByteRate(SfdPly *hn);

/* Stores the movie's whole length in the jump record, as `time` counts of which `unit` make a second, and works out
   again the rate used for jumping. Out: 0. An invalid decoder record is reported as CRI's error 0xFF00015A.
   Nothing in either game calls it; neither game starts a movie part-way.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_SetTotTime
int SFD_SetTotTime(void *sfd, int time, int unit) {
    SfdPly *hn = sfd;
    SfdRec *timing;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF00015A);
    }
    timing = hn->see.rec;
    if (timing == 0) {
        return 0;
    }
    timing->tottime = time;
    timing->tunit = unit;
    sfsee_UpdateEByteRate(hn);
    return 0;
}
