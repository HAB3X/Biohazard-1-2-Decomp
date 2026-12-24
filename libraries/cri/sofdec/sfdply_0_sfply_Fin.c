// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_Fin.c */
/* CRI Sofdec handles: ending a movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_TrStop(SfdPly *h);

/* Stops the elements and asks for the ended state.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_Fin
int sfply_Fin(SfdPly *h) {
    int ok = sfply_TrStop(h);
    if (ok == 0) {
        h->reqStat = 6;
    }
    return ok;
}
