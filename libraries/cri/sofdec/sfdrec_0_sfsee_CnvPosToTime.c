// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_CnvPosToTime.c */
/* CRI Sofdec seeking (SFSEE): working out the time at a position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

void sfsee_SearchPosToTime(int delegate, int value, int *out, int *out_scale);

/* Works out the time, in thousandths of a second, that belongs to a file position: by the game's table if there is
   one, otherwise by dividing by the data rate.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_CnvPosToTime
void sfsee_CnvPosToTime(SfdRec *record, int value, int *out, int *out_scale) {
    int delegate = record->delegate;

    if (delegate != 0) {
        sfsee_SearchPosToTime(delegate, value, out, out_scale);
        return;
    }
    if (record->derived <= 0) {
        *out = 0;
    } else {
        *out = UTY_MulDiv(value, 1000, record->derived);
    }
    *out_scale = 1000;
}
