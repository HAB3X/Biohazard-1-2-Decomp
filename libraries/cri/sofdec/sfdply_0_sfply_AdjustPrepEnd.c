// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_AdjustPrepEnd.c */
/* CRI Sofdec handles: settling the settings of a prepared movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfply_FixAvPlay(SfdPly *h);
void sfply_AdjustSyncMode(SfdPly *h);
void sfply_AdjustEtrg(SfdPly *h);

/* Settles three things at the moment a movie becomes ready: whether it really has pictures and sound, what its clock
   follows, and which output's end ends the movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_AdjustPrepEnd
void sfply_AdjustPrepEnd(SfdPly *h) {
    sfply_FixAvPlay(h);
    sfply_AdjustSyncMode(h);
    sfply_AdjustEtrg(h);
}
