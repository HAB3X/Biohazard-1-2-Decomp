// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_scan3.c */
/* CRI Sofdec handles: getting a frame.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Gives the movie picture to show now, or none when its time has not come. It asks function 11 ("GetRead", take the
   next item) of stage 6, the picture output. When a picture comes back it notes that a picture has gone out (frmOut).
   Out: 0, or an error. An invalid decoder record is reported as CRI's error 0xFF000136.
   Runs every frame (30 a second) while a movie shows: update_movie asks for the newest picture through mwPlyGetCurFrm,
   and the player sees it on screen.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_GetFrm
int SFD_GetFrm(void *sfd, int *out) {
    SfdPly *h = sfd;
    int result;
    int value;

    *out = 0;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000136);
    }
    result = SFTRN_CallTrtTrif(h, 6, 11, (int)out, 0);
    value = *out;
    if (value != 0) {
        h->plyInf.frmOut = 1;
    }
    return result;
}
