// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern char *volatile adxps2_build;

extern int adxm_init_level;

extern AdxmThreadPrmEx adxm_save_tprm;

extern volatile int adxm_id_main;

extern int adxm_main_prio_def;

extern int adxm_init_ex;

void _adxm_lock(void *obj);

void _adxm_unlock(void *obj);

void adxm_goto_mwidle_border(void *obj);

void adxm_goto_usridle_border(void *obj);

void adxm_SetupSafeThrd(void);

void adxm_SetupVsyncThrd(void);

void adxm_SetupFsThrd(void);

void adxm_SetupMwIdleThrd(void);

void create_start_and_prioritize_cri_worker_12abf8_candidate(void);

void create_start_prioritize_cri_worker_12af60_return_other_worker_id_candidate(void);

/* Sets up the CRI server threads on the first call (the priorities given, or the defaults), and counts the
   calls. Unlike ADXM_SetupThrd it also starts the user vsync and user idle threads. The same code as DW4's
   ADXM_SetupThrdEx, whose priorities come with stacks for those two threads. */
// src: DW4 src/cri/adxps2.c ADXM_SetupThrdEx
void initialize_extended_six_worker_cri_configuration_on_first_reference_candidate(AdxmThreadPrmEx *tprm)  {
    struct ThreadParam param;

    adxps2_build;
    if (adxm_init_level == 0) {
        SVM_Init();
        SVM_SetCbLock(_adxm_lock, 0);
        SVM_SetCbUnlock(_adxm_unlock, 0);
        if (tprm == 0) {
            adxm_save_tprm.mainPrio = 24;
            adxm_save_tprm.lockPrio = 1;
            adxm_save_tprm.safePrio = 8;
            adxm_save_tprm.usrVsyncPrio = 15;
            adxm_save_tprm.vsyncPrio = 16;
            adxm_save_tprm.fsPrio = 18;
            adxm_save_tprm.mwIdlePrio = 25;
            adxm_save_tprm.usrIdlePrio = 26;
        } else {
            adxm_save_tprm.mainPrio = tprm->mainPrio;
            adxm_save_tprm.lockPrio = tprm->lockPrio;
            adxm_save_tprm.safePrio = tprm->safePrio;
            adxm_save_tprm.usrVsyncPrio = tprm->usrVsyncPrio;
            adxm_save_tprm.vsyncPrio = tprm->vsyncPrio;
            adxm_save_tprm.fsPrio = tprm->fsPrio;
            adxm_save_tprm.mwIdlePrio = tprm->mwIdlePrio;
            adxm_save_tprm.usrIdlePrio = tprm->usrIdlePrio;
        }
        adxm_id_main = GetThreadId();
        ReferThreadStatus(adxm_id_main, &param);
        adxm_main_prio_def = param.currentPriority;
        adxm_SetupSafeThrd();
        create_start_and_prioritize_cri_worker_12abf8_candidate();
        adxm_SetupVsyncThrd();
        adxm_SetupFsThrd();
        adxm_SetupMwIdleThrd();
        create_start_prioritize_cri_worker_12af60_return_other_worker_id_candidate();
        ChangeThreadPriority(adxm_id_main, adxm_save_tprm.mainPrio);
        SVM_SetCbBdr(6, adxm_goto_mwidle_border, 0);
        SVM_SetCbBdr(7, adxm_goto_usridle_border, 0);
        adxm_init_ex = 1;
    }
    adxm_init_level++;
}
