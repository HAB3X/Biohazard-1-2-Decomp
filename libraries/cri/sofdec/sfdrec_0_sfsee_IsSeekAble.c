// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_IsSeekAble.c */
/* CRI Sofdec seeking (SFSEE): whether a seek is possible.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfsee_IsHeadAnalyEnd(SfdRec *record, int *finished);

/* Says, through `ready`, whether a jump record can turn times into file places: the reading has finished and it has a
   table or a data rate (1), or not (0).
   Runs from the jump functions (SFD_IsSeekAble, SFD_CnvPosToTime, SFD_CnvTimeToPos), which nothing in either game
   calls.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_IsSeekAble
void sfsee_IsSeekAble(SfdRec *record, int *ready) {
    int finished;
    *ready = 0;
    if (record == 0) {
        return;
    }
    sfsee_IsHeadAnalyEnd(record, &finished);
    if (finished != 0) {
        if (record->posTable != 0 || record->derived > 0) {
            *ready = 1;
        }
    }
}
