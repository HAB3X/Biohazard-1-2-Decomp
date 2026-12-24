// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfpl2_TrPause.c */
/* CRI Sofdec handles: pausing the audio output.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Passes a pause on to the sound-output stage.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfpl2_TrPause
int sfpl2_TrPause(SfdPly *h, int value) {
    int result = SFTRN_CallTrtTrif(h, 7, 8, value, 0);

    if (result != 0) {
        return result;
    }
    return 0;
}
