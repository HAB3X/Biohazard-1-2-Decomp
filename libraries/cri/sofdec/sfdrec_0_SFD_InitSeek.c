// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFD_InitSeek.c */
/* CRI Sofdec seeking (SFSEE): clearing the records.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfsee_InitSeekInf(SfdRec *rec);

/* Clears `count` jump records, one after another.
   Nothing in either game calls it; neither game starts a movie part-way.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_InitSeek
void SFD_InitSeek(SfdRec *recs, int count) {
    int i;
    for (i = 0; i < count; i++) {
        sfsee_InitSeekInf(&recs[i]);
    }
}
