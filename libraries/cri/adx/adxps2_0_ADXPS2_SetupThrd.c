// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_SetupThrd.c */
/* CRI ADX on the PS2: setting up the threads from four priorities.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adx_ps2.h"

#define ADXPS2_MWIDLE_PRIO 25

/* Sets up the library's background jobs from four priorities the game gives; the file job's is placed just after the
   screen-refresh job's. With nothing given, the defaults are used.
   No code in either game calls it: set_up_file_systems calls ADXM_SetupThrd itself.
   Name: from Digimon World 4's decomp (CRI's own name). */
// src: DW4 src/cri/adxps2.c ADXPS2_SetupThrd
void ADXPS2_SetupThrd(Adxps2ThreadPrm *prm) {
    AdxmThreadPrm tprm;
    AdxmThreadPrm *tprmp;
    if (prm != 0) {
        tprm.mainPrio = prm->mainPrio;
        tprm.lockPrio = prm->lockPrio;
        tprm.safePrio = prm->safePrio;
        tprm.vsyncPrio = prm->vsyncPrio;
        tprm.fsPrio = tprm.vsyncPrio + 1;
        tprm.mwIdlePrio = ADXPS2_MWIDLE_PRIO;
        tprmp = &tprm;
    } else {
        tprmp = 0;
    }
    ADXM_SetupThrd(tprmp);
}
