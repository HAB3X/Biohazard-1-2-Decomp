// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_1.c */
/* CRI ADX on the PS2: making the file system thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define _StartThread StartThread
#define adxm_fs_stack adxm_stack_fs
#define adxm_fs_thid adxm_id_fs
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_tprm adxm_save_tprm
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern AdxmThreadPrmEx adxm_tprm;
extern volatile int adxm_fs_thid;
char adxm_fs_stack[4096] = {0};
extern int adxm_main_init_prio;

void adxm_fs_proc(void *arg);

/* Makes and starts the library's file job, with 4,096 bytes of memory of its own, and gives it its priority (which job
   the console runs first when several are ready). ADXM_SetupThrd calls it when the jobs are set up at start-up
   (ADXM_SetupThrdEx too).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c adxm_SetupFsThrd
void adxm_SetupFsThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_fs_proc;
    param.stack = adxm_fs_stack;
    param.stackSize = 4096;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_fs_thid = CreateThread(&param);
    adxm_fs_thid; /* match: the game reads the job's number once more here and does not use it */
    _StartThread(adxm_fs_thid, 0);
    ChangeThreadPriority(adxm_fs_thid, adxm_tprm.fsPrio);
}
