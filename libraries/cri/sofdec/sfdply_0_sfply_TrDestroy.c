// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_TrDestroy.c */
/* CRI Sofdec handles: freeing the elements.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Frees every stage of a decoder; the decoder record is free after it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_TrDestroy
int sfply_TrDestroy(SfdPly *h) {
    h->stat = 0;
    h->reqStat = 0;
    return SFTRN_CallTrSetup(h, 4);
}
