// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_SetupThrd.c */
/* CRI ADX on the PS2: setting up the threads from four priorities.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

#define ADXPS2_MWIDLE_PRIO 25

void ADXPS2_SetupThrd(Adxps2ThreadPrm *prm) __asm__("expand_legacy_four_word_CRI_worker_configuration_and_initialize");
/* the symbol lists have DW4's name ADXPS2_SetupThrd on ADXM_SetupThrd */
void ADXM_SetupThrd(AdxmThreadPrm *tprm) __asm__("ADXPS2_SetupThrd");

/* Sets up the library's background jobs from four priorities the game gives; the file job's is placed just after the
   screen-refresh job's. With nothing given, the defaults are used.
   No code in either game calls it: the game's start-up call to ADXPS2_SetupThrd (set_up_file_systems) reaches
   ADXM_SetupThrd's code instead.
   Name: from Digimon World 4's decomp (CRI's own name); the symbol list keeps a fan's label for it, because the name
   ADXPS2_SetupThrd sits on ADXM_SetupThrd's code.
   Games: Both games.
   Versions: Japanese. */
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
