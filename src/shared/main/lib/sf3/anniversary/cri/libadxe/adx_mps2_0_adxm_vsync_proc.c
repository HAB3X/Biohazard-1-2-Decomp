// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sf3/common.h"
#include "sf3/private/libadxe/svm.h"
#include "sf3/cri_adxt.h"
#include "sf3/adx_ps2.h"
#include "sf3/cri_xpt.h"
#include "sf3/eekernel.h"
#include "sf3/eeregs.h"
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
