// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFD_CnvTimeToPos.c */
/* CRI Sofdec seeking (SFSEE): the position of a time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfsee_IsSeekAble(SfdRec *record, int *ready);
void sfsee_CnvTimeToPos(SfdRec *record, int scale, int divisor, int *out);

/* Gives the position in the movie file that belongs to a playing time; 0 until the jump record is ready. Out: 0. An
   invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_CnvTimeToPos
int SFD_CnvTimeToPos(SfdPly *hn, int scale, int divisor, int *out) {
    SfdRecSlot *see;
    int ready;

    *out = 0;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000156);
    }
    see = &hn->see;
    sfsee_IsSeekAble(see->rec, &ready);
    if (ready == 0) {
        return 0;
    }
    sfsee_CnvTimeToPos(see->rec, scale, divisor, out);
    return 0;
}
