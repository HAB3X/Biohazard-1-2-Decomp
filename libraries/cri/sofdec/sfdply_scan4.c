// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_scan4.c */
/* CRI Sofdec handles: which output ends a movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Sets setting 25, the rule for when the movie ends, by what the movie has. The rules: 0 when both outputs have ended,
   1 when the sound output has ended, 2 when the picture output has ended, 3 when either has ended. A movie with sound
   only gets 1, pictures only 2, both keeps the rule already chosen, and one with neither gets 3.
   Runs once as a movie finishes getting ready (from sfply_AdjustPrepEnd).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_AdjustEtrg
void sfply_AdjustEtrg(SfdPly *h) {
    int *c = h->cond;
    unsigned int mask;
    int value;
    mask = 0;
    if (c[SFD_COND_AUDIO] == 1) {
        mask = 1;
    }
    if (c[SFD_COND_VIDEO] == 1) {
        mask |= 2;
    }
    switch (mask) {
    case 1:
        value = 1;
        break;
    case 2:
        value = 2;
        break;
    case 3:
        value = SFSET_GetCond(h, 25);
        break;
    default:
        value = 3;
        break;
    }
    SFSET_SetCond(h, 25, value);
}
