// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sftim_scan3.c */
/* CRI Sofdec clock: how long the time stands still. The casts to volatile stand for members that the vertical blank
   interrupt changes; SfdTim does not declare them so.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Starts afresh the measure of how long the movie's time has stood still, because the time has just moved.
   Name: from Digimon World 4's decomp. Runs while a movie plays, each time the library reads the clock afresh
   (sftim_UpdateTime).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sftim_ResetVtimeTmr
void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim) {
    if (SFSET_GetCond(hn, 71) == 1) {
        tim->chg_base = *(volatile int *)&tim->stream_pos;
    } else {
        tim->chg_base = *(volatile int *)&tim->decoded_pos;
    }
}
