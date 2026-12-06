// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"
#define ADXPS2_MWIDLE_PRIO 25

void ADXPS2_SetupThrd(Adxps2ThreadPrm *prm) __asm__("expand_legacy_four_word_CRI_worker_configuration_and_initialize");

void ADXM_SetupThrd__as_ADXPS2_SetupThrd(AdxmThreadPrm *tprm) __asm__("ADXPS2_SetupThrd");

// src: DW4 src/cri/adxps2.c ADXPS2_SetupThrd
void ADXPS2_SetupThrd(Adxps2ThreadPrm *prm)  {
    AdxmThreadPrm tprm;
    AdxmThreadPrm *tprmp;
    if (prm != 0) {
        /* matching construct: permuter — the copy of the main priority is written first */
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
    ADXM_SetupThrd__as_ADXPS2_SetupThrd(tprmp);
}
