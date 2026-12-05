// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define _StartThread StartThread
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_mwidle_thid adxm_id_mwidle
#define adxm_mwidle_thrd adxm_mwidle_proc
#define adxm_tprm adxm_save_tprm
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern AdxmThreadPrmEx adxm_tprm;

extern volatile int adxm_mwidle_thid;

extern char adxm_mwidle_stack[];

extern int adxm_main_init_prio;

int adxm_SuspendThread(int threadId);

void adxm_mwidle_thrd(void *arg);

int adxm_SuspendThread(int threadId);

// src: DW4 src/cri/adxps2.c adxm_SetupMwIdleThrd
void adxm_SetupMwIdleThrd(void)  {
    struct ThreadParam param;
    param.entry = adxm_mwidle_thrd;
    param.stack = adxm_mwidle_stack;
    param.stackSize = 8192;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_mwidle_thid = CreateThread(&param);
    adxm_mwidle_thid; /* matching construct: retail re-reads the thread id after each use (dead load) */
    _StartThread(adxm_mwidle_thid, 0);
    ChangeThreadPriority(adxm_mwidle_thid, adxm_tprm.mwIdlePrio);
    adxm_SuspendThread(adxm_mwidle_thid);
    adxm_mwidle_thid; /* matching construct: dead re-read, as above */
}
