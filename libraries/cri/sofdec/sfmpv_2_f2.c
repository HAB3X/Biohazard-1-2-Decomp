// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfmpv_2_f2.c */
/* CRI Sofdec video: moving the read position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Marks `n` bytes of the picture stage's input area (the area that feeds stage 2, the picture decoder) as used up. Out:
   0, or an error.
   No C code calls it; one function still in assembly in the game calls it.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_RingAddRead
int sfmpv_RingAddRead(SfdPly *player, int n) {
    int ret = SFBUF_RingAddRead(player, player->trn[2].bufIn, n);
    if (ret != 0) {
        return ret;
    }
    return 0;
}
