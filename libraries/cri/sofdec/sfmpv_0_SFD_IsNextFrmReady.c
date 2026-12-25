// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_0_SFD_IsNextFrmReady.c */
/* CRI Sofdec video: whether the next frame is there.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int SFMPVF_IsNextFrmReady(SfdPly *player);

/* Says whether a decoded picture is ready to follow the one on screen (1) or not (0). An invalid decoder record is
   reported as CRI's error 0xFF000183 and gives 0.
   Called by the movie library's mwPlyIsNextFrmReady.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFD_IsNextFrmReady
int SFD_IsNextFrmReady(void *sfd) {
    SfdPly *player = sfd;
    if (SFLIB_CheckHn(player) != 0) {
        SFLIB_SetErr(0, 0xFF000183);
        return 0;
    }
    return SFMPVF_IsNextFrmReady(player);
}
