// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_CnvTimeToPos.c */
/* CRI Sofdec seeking (SFSEE): working out the position of a time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

void sfsee_SearchTimeToPos(int table, int scale, int divisor, int *out);

/* Works out the place in the file (bytes from its start) that belongs to a time given as `scale` counts of which
   `divisor` make a second: by the game's table if there is one, otherwise by multiplying by the data rate (bytes a
   second).
   Runs from SFD_CnvTimeToPos, which nothing in either game calls.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_CnvTimeToPos
void sfsee_CnvTimeToPos(SfdRec *record, int scale, int divisor, int *out) {
    int table = record->posTable;
    if (table != 0) {
        sfsee_SearchTimeToPos(table, scale, divisor, out);
        return;
    }
    *out = UTY_MulDiv(record->derived, scale, divisor);
}
