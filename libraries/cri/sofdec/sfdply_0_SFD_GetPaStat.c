// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_GetPaStat.c */
/* CRI Sofdec handles: whether one is paused.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Says whether a movie is paused: 1 when it is. A decoder record that is not real or not in use is reported (error
   0xFF000141, part 0x00, the movie decoder) and gives 0. mwPlyIsPause passes it on to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_GetPaStat
int SFD_GetPaStat(void *sfd) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        SFLIB_SetErr(0, 0xFF000141);
        return 0;
    }
    return h->pause;
}
