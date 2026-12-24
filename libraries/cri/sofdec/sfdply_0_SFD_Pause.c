// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_Pause.c */
/* CRI Sofdec handles: pausing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int SFPL2_Pause(SfdPly *h, unsigned int mode);

/* Pauses a movie or lets it carry on. Asking for a pause when already paused moves the movie on by one picture. In:
   the decoder; 1 to pause, 0 to carry on. Out: 0, or an error. An invalid decoder record is an error.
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
