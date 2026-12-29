// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_SetupUsrVsyncThrd.c */
/* CRI ADX on the PS2: the user vertical sync thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md. */
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern AdxmThreadPrmEx adxm_save_tprm;
extern volatile int adxm_id_usrvsync;
char adxm_stack_usrvsync[4096] = {0};
extern int adxm_main_prio_def;

void adxm_usrvsync_proc(void *arg);

/* Makes and starts the job that runs the game's own screen-refresh functions, with 4,096 bytes of memory of its own,
   and gives it its priority (which job the console runs first when several are ready). The source tag below names a
   different function: the donor's function whose code is the same as this one's. Only ADXM_SetupThrdEx calls it, and no
   code in either game calls that, so this job is never made.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name). */
// src: DW4 src/cri/adxps2.c adxm_SetupFsThrd (the same bytes as this function, under the donor's name)
void adxm_SetupUsrVsyncThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_usrvsync_proc;
    param.stack = adxm_stack_usrvsync;
    param.stackSize = 4096;
    param.initPriority = adxm_main_prio_def;
    param.gpReg = _gp;
    adxm_id_usrvsync = CreateThread(&param);
    adxm_id_usrvsync; /* match: the game reads the job's number once more here and does not use it */
    StartThread(adxm_id_usrvsync, 0);
    ChangeThreadPriority(adxm_id_usrvsync, adxm_save_tprm.usrVsyncPrio);
}
