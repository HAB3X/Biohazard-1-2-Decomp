// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_Start.c */
/* CRI Sofdec handles: asking for the playing state.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Notes that the "playing" state is wanted; the decoder's round moves towards it. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_Start
int sfply_Start(SfdPly *h) {
    h->reqStat = 4;
    return 0;
}
