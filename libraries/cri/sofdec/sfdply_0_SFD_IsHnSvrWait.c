// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_IsHnSvrWait.c */
/* CRI Sofdec handles: whether the server has nothing to do for one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Says whether there is nothing for the round to do for one decoder: its movie is not under way, or nothing has
   changed since last time.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_IsHnSvrWait
int SFD_IsHnSvrWait(void *sfd) {
    SfdPly *h = sfd;
    if (h->stat < 1 || h->stat > 4) {
        return 1;
    }
    return h->pending == 0;
}
