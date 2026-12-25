// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFPL2_Pause.c */
/* CRI Sofdec handles: counting pauses.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfpl2_PauseExec(SfdPly *h, int mode);

/* Pauses a movie (`mode` 1), lets it carry on (0), or moves it on by one picture (2, only while playing: decoder state
   4). Pauses are counted, because two things can ask for one at once (the game, and the decoder itself when data runs
   short): the clock and sound stop on the first pause and start again only when the count is back to 0. Out: 0, or an
   error from the stages. SFD_Pause and sfply_ChkBpa call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
