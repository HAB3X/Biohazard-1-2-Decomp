// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFSEE_InitHn.c */
/* CRI Sofdec seeking (SFSEE): a new handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Sets a new decoder up with no jump record and no jump asked for.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFSEE_InitHn
void SFSEE_InitHn(SfdRecSlot *slot) {
    SfdRecSub *sub = &slot->sub;
    sub->rsv = 0;
    sub->time = -3;
    sub->unit = 1;
    slot->rec = 0;
}
