// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfpl2_PauseExec.c */
/* CRI Sofdec handles: pausing the clock and the elements.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfpl2_TrPause(SfdPly *h, int value);

/* Carries a pause out, or lifts it (`mode` 1 pause, 2 one-picture step, 0 carry on), for a movie that has been asked to
   stand by or to play (wanted state 3 or 4): it pauses or restarts the movie clock and the sound output. For other
   movies nothing happens. Out: 0, or the sound output's error. SFPL2_Pause calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
