// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFD_CnvPosToTime.c */
/* CRI Sofdec seeking (SFSEE): the time at a position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfsee_IsSeekAble(SfdRec *record, int *ready);
void sfsee_CnvPosToTime(SfdRec *record, int value, int *out, int *out_scale);

/* Gives the playing time that belongs to a position in the movie file; 0 until the jump record is ready. Out: 0. An
   invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_CnvPosToTime
int SFD_CnvPosToTime(SfdPly *hn, int value, int *out, int *out_scale) {
    SfdRecSlot *see;
    int ready;

    *out = 0;
    *out_scale = 1;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000157);
    }
    see = &hn->see;
    sfsee_IsSeekAble(see->rec, &ready);
    if (ready == 0) {
        return 0;
    }
    sfsee_CnvPosToTime(see->rec, value, out, out_scale);
    return 0;
}
