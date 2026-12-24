// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_Start.c */
/* CRI Sofdec handles: starting a movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_Start(SfdPly *h);

/* Asks a movie to start playing. (With the "only read the header" setting on, it only gets ready.) Out: 0. An
   invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_Start
int SFD_Start(void *sfd) {
    SfdPly *h = sfd;
    int ret;

    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000132);
    }
    if (SFSET_GetCond(h, 47) == 1) {
        ret = SFPL2_Standby(h);
    } else {
        ret = sfply_Start(h);
    }
    h->pending = 1;
    return ret;
}
