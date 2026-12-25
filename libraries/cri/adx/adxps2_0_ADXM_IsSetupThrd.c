// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_IsSetupThrd.c */
/* CRI ADX on the PS2: whether the threads are there.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxm_setup_count adxm_init_level
#include "cri/adx_ps2.h"

extern int adxm_setup_count;

/* Says whether the library's own background jobs have been set up.
   ADXT_Init asks it when the sound library starts, and so do the movie player's jobs (MWSFSVR_MainThrdProc and others).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_IsSetupThrd
int ADXM_IsSetupThrd(void) {
    return adxm_setup_count != 0;
}
