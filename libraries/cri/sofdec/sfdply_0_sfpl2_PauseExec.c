// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfpl2_PauseExec.c */
/* CRI Sofdec handles: pausing the clock and the elements.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfpl2_TrPause(SfdPly *h, int value);

/* Carries a pause out, for a movie that has been asked to get ready or to play: pauses the clock and the sound.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfpl2_PauseExec
int sfpl2_PauseExec(SfdPly *h, int mode) {
    if (h->reqStat != 3 && h->reqStat != 4) {
        return 0;
    }
    SFTIM_Pause(h, mode);
    return sfpl2_TrPause(h, mode);
}
