// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define _StartThread StartThread
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_tprm adxm_save_tprm
#ifdef VERSION_F2   /* File 2's names for these */
#define adxm_vsync_stack adxm_stack_vsync
#endif
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern AdxmThreadPrmEx adxm_tprm;

extern volatile int adxm_vsync_thid;

extern char adxm_vsync_stack[];

extern int adxm_main_init_prio;

void adxm_vsync_proc(void *arg);

// src: DW4 src/cri/adxps2.c adxm_SetupVsyncThrd
void adxm_SetupVsyncThrd(void)  {
    struct ThreadParam param;
    param.entry = adxm_vsync_proc;
    param.stack = adxm_vsync_stack;
    param.stackSize = 4096;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_vsync_thid = CreateThread(&param);
    adxm_vsync_thid; /* matching construct: retail re-reads the thread id after each use (dead load) */
    _StartThread(adxm_vsync_thid, 0);
    ChangeThreadPriority(adxm_vsync_thid, adxm_tprm.vsyncPrio);
}
