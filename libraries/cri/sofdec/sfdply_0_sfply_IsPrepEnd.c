// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_IsPrepEnd.c */
/* CRI Sofdec handles: whether a movie is prepared.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Says whether a movie is ready to start: each output that is being played (stage 6 pictures, setting 5; stage 7 sound,
   setting 6) is either ready or already at its end; an output switched off counts as ready. Out: 1 when ready.
   sfply_StatPrep asks it on each round while the movie gets ready.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_IsPrepEnd
int sfply_IsPrepEnd(SfdPly *h) {
    int video;
    int audio;

    if (SFSET_GetCond(h, SFD_COND_VIDEO) == 0) {
        video = 1;
    } else {
        video = SFTRN_GetPrepFlg(h, 6);
        video |= SFTRN_GetTermFlg(h, 6);
    }
    if (SFSET_GetCond(h, SFD_COND_AUDIO) == 0) {
        audio = 1;
    } else {
        audio = SFTRN_GetPrepFlg(h, 7);
        audio |= SFTRN_GetTermFlg(h, 7);
    }
    if (video != 0 && audio != 0) {
        return 1;
    }
    return 0;
}
