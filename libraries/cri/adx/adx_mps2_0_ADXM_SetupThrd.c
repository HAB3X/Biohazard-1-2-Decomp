// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_ADXM_SetupThrd.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_mps2.c. The functions below compile to the same bytes as Outbreak's. The donor file's
   other parts are only declared here. The words these comments use are explained in libraries/README.md. */

#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern char *volatile adxps2_build;
extern int adxm_init_level;
extern AdxmThreadPrmEx adxm_save_tprm;
extern volatile int adxm_vsync_waiting;
extern volatile int adxm_id_main;
extern int adxm_main_prio_def;

void adxm_lock();
void adxm_unlock();
void adxm_goto_mwidle_border();
void adxm_SetupSafeThrd(void);
void adxm_SetupVsyncThrd(void);
void adxm_SetupFsThrd(void);
void adxm_SetupMwIdleThrd(void);

/* Sets up the sound library's own background jobs, so sound keeps playing smoothly whatever the game is doing. In:
   `tprm`, the priorities to give them (on this console a lower number runs first), or nothing for the defaults. The
   game's file set-up runs it once at start-up (set_up_file_systems).
   Name: CRI's, from Street Fighter III's and Digimon World 4's decomps, which both have this code. */
// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c ADXM_SetupThrd
void ADXM_SetupThrd(AdxmThreadPrm *tprm) {
    struct ThreadParam param;

    adxps2_build; /* CRI's version text; reading it keeps it in the program */

    adxm_vsync_waiting = 0;

    /* Everything below runs only for the first caller. */
    if (adxm_init_level == 0) {
        /* Step 1. Start the round-and-lock part and give it this part's lock functions. */
        SVM_Init();
        SVM_SetCbLock(adxm_lock, 0);
        SVM_SetCbUnlock(adxm_unlock, 0);

        /* Step 2. Note the six priorities: the defaults, or the caller's. */
        if (tprm == 0) {
            adxm_save_tprm.mainPrio = 24;
            adxm_save_tprm.lockPrio = 1;
            adxm_save_tprm.safePrio = 8;
            adxm_save_tprm.vsyncPrio = 16;
            adxm_save_tprm.fsPrio = 18;
            adxm_save_tprm.mwIdlePrio = 25;
        } else {
            adxm_save_tprm.mainPrio = tprm->mainPrio;
            adxm_save_tprm.lockPrio = tprm->lockPrio;
            adxm_save_tprm.safePrio = tprm->safePrio;
            adxm_save_tprm.vsyncPrio = tprm->vsyncPrio;
            adxm_save_tprm.fsPrio = tprm->fsPrio;
            adxm_save_tprm.mwIdlePrio = tprm->mwIdlePrio;
        }

        /* Step 3. Remember the game's main job and its priority. */
        adxm_id_main = GetThreadId();
        ReferThreadStatus(adxm_id_main, &param);
        adxm_main_prio_def = param.currentPriority;
        /* Step 4. Start the four jobs: the guard job, the screen-refresh job, the file job and the idle job. */
        adxm_SetupSafeThrd();
        adxm_SetupVsyncThrd();
        adxm_SetupFsThrd();
        adxm_SetupMwIdleThrd();
        /* Step 5. Give the game's main job its new priority, and register the idle job's handover point. */
        ChangeThreadPriority(adxm_id_main, adxm_save_tprm.mainPrio);
        SVM_SetCbBdr(6, adxm_goto_mwidle_border, 0);
    }

    adxm_init_level += 1;
}
