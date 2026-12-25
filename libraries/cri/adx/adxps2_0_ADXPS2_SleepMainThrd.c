// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_SleepMainThrd.c */
/* CRI ADX on the PS2: the main thread's sleep.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

extern volatile int adxm_vsync_waiting;

void adxm_SleepThread(void);

/* Puts the game's main job to sleep until the next screen refresh wakes it.
   The movie library's ADXM_WaitVsync (sfdlib.c) calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXPS2_SleepMainThrd
void ADXPS2_SleepMainThrd(void) {
    adxm_vsync_waiting = 1;
    adxm_SleepThread();
}
