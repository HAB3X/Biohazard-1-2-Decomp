// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_SetupMwIdleThrd.c */
/* CRI ADX on the PS2: the two idle threads.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define _StartThread StartThread
/* likely: adxm_SetupUsrIdleThrd (high; adxm_SetupMwIdleThrd's code for adxm_usridle_proc) */
#define adxm_stack_usridle D_001F82F0
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_mwidle_thid adxm_id_mwidle
#define adxm_mwidle_thrd adxm_mwidle_proc
#define adxm_tprm adxm_save_tprm
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern AdxmThreadPrmEx adxm_tprm;
extern volatile int adxm_mwidle_thid;
char adxm_mwidle_stack[8192] = {0};
extern int adxm_main_init_prio;
char adxm_stack_usridle[8192] = {0};
extern volatile int adxm_id_usridle;

int adxm_SuspendThread(int threadId);
void adxm_mwidle_thrd(void *arg);
void adxm_usridle_proc(void *arg);

/* Makes and starts the library's idle job, with 8,192 bytes of memory of its own, and gives it its priority (which job
   the console runs first when several are ready). It is then put on hold until first needed. ADXM_SetupThrd calls it
   when the jobs are set up at start-up (ADXM_SetupThrdEx too).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c adxm_SetupMwIdleThrd
void adxm_SetupMwIdleThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_mwidle_thrd;
    param.stack = adxm_mwidle_stack;
    param.stackSize = 8192;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_mwidle_thid = CreateThread(&param);
    adxm_mwidle_thid; /* match: the game reads the job's number once more here and does not use it */
    _StartThread(adxm_mwidle_thid, 0);
    ChangeThreadPriority(adxm_mwidle_thid, adxm_tprm.mwIdlePrio);
    adxm_SuspendThread(adxm_mwidle_thid);
    adxm_mwidle_thid; /* match: as above */
}

/* Makes and starts the job that runs the game's own idle functions, with 8,192 bytes of memory of its own, and gives it
   its priority (which job the console runs first when several are ready). It is then put on hold until first needed.
   Only ADXM_SetupThrdEx calls it, and no code in either game calls that, so this job is never made.
   Name: from Auto Modellista's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void adxm_SetupUsrIdleThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_usridle_proc;
    param.stack = adxm_stack_usridle;
    param.stackSize = 8192;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_id_usridle = CreateThread(&param);
    adxm_id_usridle; /* match: as above */
    _StartThread(adxm_id_usridle, 0);
    ChangeThreadPriority(adxm_id_usridle, adxm_tprm.usrIdlePrio);
    adxm_SuspendThread(adxm_id_usridle);
    adxm_mwidle_thid; /* match: as above; the game reads the library's idle job's number here, not this one's */
}
