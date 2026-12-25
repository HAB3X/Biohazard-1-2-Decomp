// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > sfadx_f2.c */
/* CRI Sofdec audio: moving the read position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Moves the read point of a movie's sound input area on by `n` bytes, after they have been used. Runs while a movie
   plays, each time the movie's sound part passes data on to the sound decoder (sfadxt_SupplyData). Out: 0, or
   SFBUF_RingAddRead's error.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_RingAddRead
int sfadxt_RingAddRead(SfdPly *h, int n) {
    int ret = SFBUF_RingAddRead(h, h->trn[3].bufIn, n);
    if (ret != 0) {
        return ret;
    }
    return 0;
}
