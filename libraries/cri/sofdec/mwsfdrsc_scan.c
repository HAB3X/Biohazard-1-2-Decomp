// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdrsc_scan.c */
/* CRI Sofdec player: letting the idle thread run.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfdrsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void ADXM_WaitVsync(void);

/* Lets the movie decode for one screen refresh: hands the scratchpad to the movie, waits for the refresh (during
   which the idle job decodes), and hands it back. flmwFlip calls it at the end of every frame (30 a second) while a
   movie streams from the disc, in place of a plain wait for the screen refresh.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfdrsc.c mwPlySwitchToIdle
void mwPlySwitchToIdle(void) {
    mwPlySaveRsc();
    ADXM_WaitVsync();
    mwPlyRestoreRsc();
}

