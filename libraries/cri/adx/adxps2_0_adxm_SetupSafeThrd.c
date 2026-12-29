// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_SetupSafeThrd.c */
/* CRI ADX on the PS2: the safe thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md. */
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern AdxmThreadPrmEx adxm_save_tprm;
extern volatile int adxm_id_safe;
char adxm_safe_stack[2048] = {0};
extern int adxm_main_prio_def;

int adxm_SuspendThread(int threadId);
void adxm_safe_proc(void *arg);

/* Makes and starts the library's guard job, with 2,048 bytes of memory of its own, and gives it its priority (which
   job the console runs first when several are ready). The guard job only counts, just below the lock's priority and
   above the library's other jobs, so the console always has a job to run while the lock is held (see adxm_safe_proc).
   It is put on hold straight away. ADXM_SetupThrd calls it when the jobs are set up at start-up (ADXM_SetupThrdEx too).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxps2.c adxm_SetupSafeThrd
void adxm_SetupSafeThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_safe_proc;
    param.stack = adxm_safe_stack;
    param.stackSize = 2048;
    param.initPriority = adxm_main_prio_def;
    param.gpReg = _gp;
    adxm_id_safe = CreateThread(&param);
    adxm_id_safe; /* match: the game reads the job's number once more here and does not use it */
    StartThread(adxm_id_safe, 0);
    if (adxm_id_safe != 0) {
        adxm_SuspendThread(adxm_id_safe);
        adxm_id_safe; /* match: as above */
    }
    ChangeThreadPriority(adxm_id_safe, adxm_save_tprm.safePrio);
}
