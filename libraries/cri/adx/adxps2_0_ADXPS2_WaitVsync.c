// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_WaitVsync.c */
/* CRI ADX on the PS2: waiting for the vertical sync.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXM_ExecVsyncFrame ADXM_WaitVsync
#include "cri/adx_ps2.h"

/* Waits for the next screen refresh.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXPS2_WaitVsync
void ADXPS2_WaitVsync(void) {
    ADXM_ExecVsyncFrame();
}
