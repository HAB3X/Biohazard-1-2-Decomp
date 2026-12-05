// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define _StartThread StartThread
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_safe_thid adxm_id_safe
#define adxm_tprm adxm_save_tprm
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern AdxmThreadPrmEx adxm_tprm;

extern volatile int adxm_safe_thid;

extern char adxm_safe_stack[];

extern int adxm_main_init_prio;

int adxm_SuspendThread(int threadId);

void adxm_safe_proc(void *arg);

int adxm_SuspendThread(int threadId);

// src: DW4 src/cri/adxps2.c adxm_SetupSafeThrd
void adxm_SetupSafeThrd(void)  {
    struct ThreadParam param;
    param.entry = adxm_safe_proc;
    param.stack = adxm_safe_stack;
    param.stackSize = 2048;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_safe_thid = CreateThread(&param);
    adxm_safe_thid; /* matching construct: retail re-reads the thread id after each use (dead load) */
    _StartThread(adxm_safe_thid, 0);
    if (adxm_safe_thid != 0) {
        adxm_SuspendThread(adxm_safe_thid);
        adxm_safe_thid; /* matching construct: dead re-read, as above */
    }
    ChangeThreadPriority(adxm_safe_thid, adxm_tprm.safePrio);
}
