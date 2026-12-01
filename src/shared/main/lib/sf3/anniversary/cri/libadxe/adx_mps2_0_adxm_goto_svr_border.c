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


extern char D_0021C138[];
// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_goto_svr_border
void adxm_goto_svr_border(Sint32 tid, Sint32 priority) {
    Sint32 var_s0;

    if (tid != TH_SELF) {
        adxm_goto_border_flag = 1;

        ChangeThreadPriority(tid, adxm_save_tprm[0]);

        for (var_s0 = 0; var_s0 < 200000000; var_s0++) {
            adxm_WakeupThread(tid);
            adxm_ResumeThread(tid);

            if (adxm_goto_border_flag == 0) {
                break;
            }
        }

        if (var_s0 == 200000000) {
            SVM_CallErr1(D_0021C138 /* "1060102: Internal Error: adxm_goto_svr_border" */);
        }

        ChangeThreadPriority(tid, priority);
        adxm_SuspendThread(tid);

        // block the tail call
        while (0) {
            // Do nothing
        }
    }
}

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


void ADXM_SetupThrd(ADXM_TPRM* tprm);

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









