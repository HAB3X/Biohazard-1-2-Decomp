// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_CnvTimeToPos.c */
/* CRI Sofdec seeking (SFSEE): working out the position of a time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

void sfsee_SearchTimeToPos(int delegate, int scale, int divisor, int *out);

/* Works out the file position that belongs to a time: by the game's table if there is one, otherwise by multiplying
   by the data rate.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_CnvTimeToPos
void sfsee_CnvTimeToPos(SfdRec *record, int scale, int divisor, int *out) {
    int delegate = record->delegate;
    if (delegate != 0) {
        sfsee_SearchTimeToPos(delegate, scale, divisor, out);
        return;
    }
    *out = UTY_MulDiv(record->derived, scale, divisor);
}
