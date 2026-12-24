// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFPL2_Pause.c */
/* CRI Sofdec handles: counting pauses.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfpl2_PauseExec(SfdPly *h, int mode);

/* Pauses a movie (1), lets it carry on (0), or moves it one picture on (2). Pauses are counted, because two things
   can ask for one at once (the game, and the decoder itself when data runs short); the movie carries on only when
   both have let go. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFPL2_Pause
int SFPL2_Pause(SfdPly *h, unsigned int mode) {
    int r = 0;
    switch (mode) {
    case 2:
        if (h->stat == 4) {
            r = sfpl2_PauseExec(h, mode);
        }
        break;
    case 1:
        if (++h->pauseCnt == mode) {
            r = sfpl2_PauseExec(h, mode);
        }
        break;
    case 0:
        if (--h->pauseCnt == 0) {
            r = sfpl2_PauseExec(h, 0);
        }
        break;
    }
    return r;
}
