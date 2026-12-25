// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_Pause.c */
/* CRI Sofdec handles: pausing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int SFPL2_Pause(SfdPly *h, unsigned int mode);

/* Pauses a movie (`sw` 1) or lets it carry on (`sw` 0). Asking for a pause when already paused moves the movie on by
   one picture (mode 2: a step; mode 1 is a fresh pause, mode 0 carry on). Carrying on when not paused does nothing. The
   decoder is marked as having work to do. Out: 0, or an error from the stages; error 0xFF000142 (part 0x00, the movie
   decoder) for a decoder record that is not real or not in use, recorded and given back. mwSfdPause calls it when the
   game pauses or carries on a movie.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_Pause
int SFD_Pause(void *sfd, int sw) {
    SfdPly *h = sfd;
    int mode;
    int pause;
    int ret;

    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000142);
    }
    pause = h->pause;
    if (sw == 0) {
        if (pause == 0) {
            return 0;
        }
        mode = 0;
    } else if (pause == 0) {
        mode = 1;
    } else {
        mode = 2;
    }
    h->pause = sw;
    ret = SFPL2_Pause(h, mode);
    h->pending = 1;
    return ret;
}
