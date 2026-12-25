// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_SetupVsyncThrd.c */
/* CRI ADX on the PS2: the thread that runs at each vertical sync.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define _StartThread StartThread
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_tprm adxm_save_tprm
#ifdef VERSION_F2   /* File 2's names for these */
#define adxm_vsync_stack adxm_stack_vsync
#endif
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern AdxmThreadPrmEx adxm_tprm;
extern volatile int adxm_vsync_thid;
char adxm_vsync_stack[4096] = {0};
extern int adxm_main_init_prio;

void adxm_vsync_proc(void *arg);

/* Makes and starts the library's screen-refresh job, with 4,096 bytes of memory of its own, and gives it its priority
   (which job the console runs first when several are ready). ADXM_SetupThrd calls it when the jobs are set up at
   start-up (ADXM_SetupThrdEx too).
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adxps2_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c adxm_SetupVsyncThrd
void adxm_SetupVsyncThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_vsync_proc;
    param.stack = adxm_vsync_stack;
    param.stackSize = 4096;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_vsync_thid = CreateThread(&param);
    adxm_vsync_thid; /* match: the game reads the job's number once more here and does not use it */
    _StartThread(adxm_vsync_thid, 0);
    ChangeThreadPriority(adxm_vsync_thid, adxm_tprm.vsyncPrio);
}
