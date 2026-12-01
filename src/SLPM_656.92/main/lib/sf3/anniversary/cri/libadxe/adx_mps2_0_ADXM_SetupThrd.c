// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define adxm_waiting_main_th_flag adxm_vsync_waiting
#include "sf3/common.h"
#include "sf3/private/libadxe/svm.h"

#include "sf3/cri_adxt.h"
#include "sf3/adx_ps2.h"
#include "sf3/cri_xpt.h"

#include "sf3/eekernel.h"
#include "sf3/eeregs.h"


#if defined(TARGET_PS2)
extern Char8* volatile adxps2_build;
extern Sint32 adxm_init_level;
extern Sint32 adxm_init_ex;
extern Sint32 adxm_save_tprm[12];
extern Sint32 adxm_lock_level;
extern Sint32 volatile adxm_goto_border_flag;
extern Sint32 volatile adxm_vsyncproc_exec_flag;
extern Sint32 volatile adxm_usrvsyncproc_exec_flag;
extern Sint32 volatile adxm_fsproc_exec_flag;
extern Sint32 volatile adxm_mwidleproc_exec_flag;
extern Sint32 adxm_usridleproc_exec_flag;
extern Sint32 volatile adxm_waiting_main_th_flag;
extern Sint64 adxm_safe_cnt;
extern Sint64 adxm_usrvsync_cnt;
extern Sint64 volatile adxm_vsync_cnt;
extern Sint64 volatile adxm_fs_cnt;
extern Sint64 volatile adxm_mwidle_cnt;
extern Sint64 adxm_usridle_cnt;
extern Sint64 adxm_vint_cnt;
extern Sint32 volatile adxm_id_safe;
extern Sint32 volatile adxm_id_usrvsync;
extern Sint32 volatile adxm_id_vsync;
extern Sint32 volatile adxm_id_fs;
extern Sint32 volatile adxm_id_main;
extern Sint32 volatile adxm_id_mwidle;
extern Sint32 volatile adxm_id_usridle;
extern Sint64 volatile adxm_safe_loop;
extern Sint64 volatile adxm_safe_exit;
extern Sint64 volatile adxm_usrvsync_loop;
extern Sint64 volatile adxm_usrvsync_exit;
extern Sint64 volatile adxm_vsync_loop;
extern Sint64 volatile adxm_vsync_exit;
extern Sint64 volatile adxm_fs_loop;
extern Sint64 volatile adxm_fs_exit;
extern Sint64 volatile adxm_mwidle_loop;
extern Sint64 volatile adxm_mwidle_exit;
extern Sint64 volatile adxm_usridle_loop;
extern Sint64 volatile adxm_usridle_exit;
extern Sint32 adxps2_exec_svr;
extern Sint32 volatile adxps2_exec_vint;
extern Sint32 (*adxm_old_cbf)(Sint32 arg);
extern Uint16 adxm_debug_bgcl;
extern Sint32 adxm_stack_safe[0x200];
extern Sint32 adxm_stack_usrvsync[0x400];
extern Sint32 adxm_stack_vsync[0x400];
extern Sint32 adxm_stack_fs[0x400];
extern Sint32 adxm_stack_mwidle[0x800];
extern Sint32 adxm_stack_usridle[0x800];
extern Sint32 adxm_cur_prio;
extern Sint32 adxm_cur_tid;
extern Sint32 adxm_main_prio_def;
#else
extern Char8* volatile adxps2_build;
extern Sint32 adxm_init_level;
extern Sint32 adxm_init_ex;
extern Sint32 adxm_save_tprm[12];
extern Sint32 adxm_lock_level;
extern Sint32 volatile adxm_goto_border_flag;
extern Sint32 volatile adxm_vsyncproc_exec_flag;
extern Sint32 volatile adxm_usrvsyncproc_exec_flag;
extern Sint32 volatile adxm_fsproc_exec_flag;
extern Sint32 volatile adxm_mwidleproc_exec_flag;
extern Sint32 adxm_usridleproc_exec_flag;
extern Sint32 volatile adxm_waiting_main_th_flag;
extern Sint64 adxm_safe_cnt;
extern Sint64 adxm_usrvsync_cnt;
extern Sint64 volatile adxm_vsync_cnt;
extern Sint64 volatile adxm_fs_cnt;
extern Sint64 volatile adxm_mwidle_cnt;
extern Sint64 adxm_usridle_cnt;
extern Sint64 adxm_vint_cnt;
extern Sint32 volatile adxm_id_safe;
extern Sint32 volatile adxm_id_usrvsync;
extern Sint32 volatile adxm_id_vsync;
extern Sint32 volatile adxm_id_fs;
extern Sint32 volatile adxm_id_main;
extern Sint32 volatile adxm_id_mwidle;
extern Sint32 volatile adxm_id_usridle;
extern Sint64 volatile adxm_safe_loop;
extern Sint64 volatile adxm_safe_exit;
extern Sint64 volatile adxm_usrvsync_loop;
extern Sint64 volatile adxm_usrvsync_exit;
extern Sint64 volatile adxm_vsync_loop;
extern Sint64 volatile adxm_vsync_exit;
extern Sint64 volatile adxm_fs_loop;
extern Sint64 volatile adxm_fs_exit;
extern Sint64 volatile adxm_mwidle_loop;
extern Sint64 volatile adxm_mwidle_exit;
extern Sint64 volatile adxm_usridle_loop;
extern Sint64 volatile adxm_usridle_exit;
extern Sint32 adxps2_exec_svr;
extern Sint32 volatile adxps2_exec_vint;
extern Sint32 (*adxm_old_cbf)(Sint32 arg);
extern Uint16 adxm_debug_bgcl;
extern Sint32 adxm_stack_safe[0x200];
extern Sint32 adxm_stack_usrvsync[0x400];
extern Sint32 adxm_stack_vsync[0x400];
extern Sint32 adxm_stack_fs[0x400];
extern Sint32 adxm_stack_mwidle[0x800];
extern Sint32 adxm_stack_usridle[0x800];
extern Sint32 adxm_cur_prio;
extern Sint32 adxm_cur_tid;
extern Sint32 adxm_main_prio_def;
#endif

#if defined(TARGET_PS2)
extern void* _gp;
#else
extern void* _gp;
#endif

extern Sint32 volatile adxt_vsync_cnt;

void adxm_ShutdownFsThrd();
void adxm_ShutdownMwIdleThrd();
void adxm_ShutdownPreProcedure();
void adxm_ShutdownSafeThrd();
void adxm_ShutdownVsyncThrd();
Sint32 adxm_ResumeThread(Sint32 tid);
Sint32 adxm_SuspendThread(Sint32 tid);
Sint32 adxm_IsSetupThrdEx();
void adxm_SleepThread();
void adxm_WakeupThread(Sint32 tid);

void _adxm_lock();

void _adxm_unlock();

void adxm_goto_svr_border(Sint32 tid, Sint32 priority);

void adxm_goto_mwidle_border();


void adxm_safe_trap();

void adxm_safe_proc();


void adxm_vsync_proc();

void adxm_fs_proc();

#if defined(TARGET_PS2)
void adxm_mwidle_proc();
#else

void adxm_mwidle_proc();
#endif


void adxm_iWakeupThread(Sint32 tid);

void adxm_WakeupThread(Sint32 tid);

void adxm_SleepThread();

Sint32 adxm_ResumeThread(Sint32 tid);

Sint32 adxm_SuspendThread(Sint32 tid);

void adxm_SetupSafeThrd();


void adxm_SetupVsyncThrd();

void adxm_SetupFsThrd();

void adxm_SetupMwIdleThrd();


Sint32 adxm_IsSetupThrdEx();








Sint32 ADXM_IsSetupThrd();



// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c ADXM_SetupThrd
void ADXM_SetupThrd(ADXM_TPRM* tprm) __asm__("ADXPS2_SetupThrd");
void ADXM_SetupThrd(ADXM_TPRM* tprm) {
    struct ThreadParam param;
    ADXM_TPRM_EX* tprm_ex = (ADXM_TPRM_EX*)tprm;

    adxps2_build;

    adxm_waiting_main_th_flag = 0;

    if (adxm_init_level == 0) {
        SVM_Init();
        SVM_SetCbLock(_adxm_lock, NULL);
        SVM_SetCbUnlock(_adxm_unlock, NULL);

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

        adxm_id_main = GetThreadId();
        ReferThreadStatus(adxm_id_main, &param);
        adxm_main_prio_def = param.currentPriority;
        adxm_SetupSafeThrd();
        adxm_SetupVsyncThrd();
        adxm_SetupFsThrd();
        adxm_SetupMwIdleThrd();
        ChangeThreadPriority(adxm_id_main, adxm_save_tprm[5]);
        SVM_SetCbBdr(6, adxm_goto_mwidle_border, 0);
    }

    adxm_init_level += 1;
}

void adxm_ShutdownPreProcedure();

void ADXM_ShutdownThrd();


void adxm_ShutdownMwIdleThrd();

void adxm_ShutdownVsyncThrd();

void adxm_ShutdownFsThrd();


void adxm_ShutdownSafeThrd();

void ADXM_Lock();

void ADXM_Unlock();


Sint32 ADXPS2_ExecVint(Sint32 arg);


Sint32 ADXM_ExecMain();


void ADXPS2_WakeupMainThrd();





void ADXPS2_SetupThrd(ADXPS2_TPRM* tprm);









