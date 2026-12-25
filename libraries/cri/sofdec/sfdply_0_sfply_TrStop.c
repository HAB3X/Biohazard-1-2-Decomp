// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_TrStop.c */
/* CRI Sofdec handles: stopping the outputs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Stops a movie. When it is playing (state 4) it first stops the sound: function 7 ("Stop") of stage 7, the sound
   output. Then it puts the decoder and its request in state 1, stopped. Out: 0, or the stage's error.
   Runs when a movie ends (sfply_Fin) or the game stops it (SFPLY_Stop).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_TrStop
int sfply_TrStop(SfdPly *h) {
    int result;
    if (h->stat == 4) {
        result = SFTRN_CallTrtTrif(h, 7, 7, 0, 0);
        if (result != 0) {
            return result;
        }
    }
    h->stat = 1;
    h->reqStat = 1;
    return 0;
}
