// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define _StartThread StartThread
#define adxm_SetupFsThrd create_start_and_prioritize_cri_worker_12abf8_candidate
#define adxm_fs_proc adxm_usrvsync_proc
#define adxm_fs_thid adxm_id_usrvsync
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_tprm adxm_init_ex
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern AdxmThreadPrmEx adxm_tprm;

extern volatile int adxm_fs_thid;

extern char adxm_fs_stack[];

extern int adxm_main_init_prio;

void adxm_usrvsync_proc(void *arg);

void adxm_fs_proc(void *arg);

// src: DW4 src/cri/adxps2.c adxm_SetupFsThrd
void adxm_SetupFsThrd(void)  {
    struct ThreadParam param;
    param.entry = adxm_fs_proc;
    param.stack = adxm_fs_stack;
    param.stackSize = 4096;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_fs_thid = CreateThread(&param);
    adxm_fs_thid; /* matching construct: retail re-reads the thread id after each use (dead load) */
    _StartThread(adxm_fs_thid, 0);
    ChangeThreadPriority(adxm_fs_thid, adxm_tprm.fsPrio);
}
