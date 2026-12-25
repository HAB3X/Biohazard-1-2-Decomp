// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_adxm_vsync_proc.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/adx_ps2_2.h"
#include "cri/cri_xpt_2.h"
#include "cri/eekernel_7.h"
#include "cri/eeregs_4.h"
#if defined(TARGET_PS2)

extern Sint32 volatile adxm_vsyncproc_exec_flag;

extern Sint64 volatile adxm_vsync_cnt;

extern Sint32 volatile adxm_id_mwidle;

extern Sint32 volatile adxm_id_usridle;

extern Sint64 volatile adxm_vsync_loop;

extern Sint64 volatile adxm_vsync_exit;

#else

extern Sint32 volatile adxm_vsyncproc_exec_flag;

extern Sint64 volatile adxm_vsync_cnt;

extern Sint32 volatile adxm_id_mwidle;

extern Sint32 volatile adxm_id_usridle;

extern Sint64 volatile adxm_vsync_loop;

extern Sint64 volatile adxm_vsync_exit;

#endif
#if defined(TARGET_PS2)
#else
#endif

Sint32 adxm_SuspendThread(Sint32 tid);

Sint32 adxm_IsSetupThrdEx();

void adxm_SleepThread();

/* The whole life of the library's screen-refresh job. Each time it is woken (once for every screen refresh) it puts
   the idle jobs to sleep, wakes the game's main job if it is waiting, runs the rounds stored for the refresh, and
   sleeps again. It ends when told to.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_vsync_proc
void adxm_vsync_proc()  {
    while (adxm_vsync_loop == 0) {
        adxm_vsync_cnt += 1;
        adxm_SuspendThread(adxm_id_mwidle);

        if (adxm_IsSetupThrdEx() == 1) {
            adxm_SuspendThread(adxm_id_usridle);
        }

        ADXPS2_WakeupMainThrd();
        adxm_vsyncproc_exec_flag = 1;
        SVM_ExecSvrVsync();
        adxm_vsyncproc_exec_flag = 0;
        adxm_SleepThread();
    }

    adxm_vsync_exit = 1;
    ExitDeleteThread();
}

#if defined(TARGET_PS2)
#else
#endif

void adxm_SleepThread();

Sint32 adxm_SuspendThread(Sint32 tid);

Sint32 adxm_IsSetupThrdEx();

void ADXPS2_WakeupMainThrd();
