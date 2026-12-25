// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_ADXM_SetupThrd.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_mps2.c. The functions below compile to the same bytes as Outbreak's. Their names stay
   in the code; the block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define adxm_waiting_main_th_flag adxm_vsync_waiting
#include "cri/common_11.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/adx_ps2_2.h"
#include "cri/cri_xpt_2.h"
#include "cri/eekernel_7.h"
#include "cri/eeregs_4.h"
extern Char8* volatile adxps2_build;

extern Sint32 adxm_init_level;

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_waiting_main_th_flag;

extern Sint32 volatile adxm_id_main;

extern Sint32 adxm_main_prio_def;
void adxm_lock();

void adxm_unlock();

void adxm_goto_mwidle_border();

void adxm_SetupSafeThrd();

void adxm_SetupVsyncThrd();

void adxm_SetupFsThrd();

void adxm_SetupMwIdleThrd();

/* Sets up the CRI server threads with the given priorities (or the defaults) on the first call, and counts
   the calls. */
/* likely: ADXM_SetupThrd (high; SF3's ADXM_SetupThrd is this code; the list's ADXPS2_SetupThrd fits
   expand_legacy_four_word_CRI_worker_configuration_and_initialize, which calls this, better) */
// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c ADXM_SetupThrd
void ADXM_SetupThrd(ADXM_TPRM* tprm) __asm__("ADXPS2_SetupThrd");

/* Sets up the sound library's own background jobs, so sound keeps playing smoothly whatever the game is doing. In:
   `tprm`, the priorities to give them (on this console a lower number runs first), or nothing for the defaults. The
   game's file set-up runs it once at start-up (ADXPS2_SetupThrd, from set_up_file_systems).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
void ADXM_SetupThrd(ADXM_TPRM* tprm)  {
    struct ThreadParam param;
    ADXM_TPRM_EX* tprm_ex = (ADXM_TPRM_EX*)tprm;

    adxps2_build;

    adxm_waiting_main_th_flag = 0;

    /* Everything below runs only for the first caller. */
    if (adxm_init_level == 0) {
        /* Step 1. Start the round-and-lock part and give it this part's lock functions. */
        SVM_Init();
        SVM_SetCbLock(adxm_lock, NULL);
        SVM_SetCbUnlock(adxm_unlock, NULL);

        /* Step 2. Note the six priorities: the defaults, or the caller's. */
        if (tprm == NULL) {
            adxm_save_tprm[5] = 24;
            adxm_save_tprm[0] = 1;
            adxm_save_tprm[1] = 8;
            adxm_save_tprm[3] = 16;
            adxm_save_tprm[4] = 18;
            adxm_save_tprm[6] = 25;
        } else {
            adxm_save_tprm[5] = tprm_ex->prio_main;
            adxm_save_tprm[0] = tprm_ex->prio_lock;
            adxm_save_tprm[1] = tprm_ex->prio_safe;
            adxm_save_tprm[3] = tprm_ex->prio_usrvsync;
            adxm_save_tprm[4] = tprm_ex->prio_vsync;
            adxm_save_tprm[6] = tprm_ex->prio_mwidle;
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
        ChangeThreadPriority(adxm_id_main, adxm_save_tprm[5]);
        SVM_SetCbBdr(6, adxm_goto_mwidle_border, 0);
    }

    adxm_init_level += 1;
}

void ADXPS2_SetupThrd(ADXPS2_TPRM* tprm);
