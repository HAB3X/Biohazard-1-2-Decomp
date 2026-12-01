// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define adxm_fs_thid adxm_id_fs
#define adxm_setup_count adxm_init_level
#define adxm_usrvsync_thid adxm_id_usrvsync
#define adxm_vsync_busy adxm_vsyncproc_exec_flag
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

typedef struct AdxmCallback {
    void (*func)(void *arg);
    void *arg;
} AdxmCallback;

#define ADXPS2_MWIDLE_PRIO 25

extern int adxm_usridle_mode;
extern int adxm_setup_count;
extern AdxmThreadPrmEx adxm_tprm;
extern int adxm_lock_level;
extern volatile int adxm_border_request;
extern volatile int adxm_vsync_busy;
extern volatile int adxm_fs_busy;
extern volatile int adxm_mwidle_busy;
extern volatile int adxm_usridle_busy;
extern volatile int adxm_usrvsync_busy;
extern volatile int adxm_vsync_waiting;
extern long long adxm_usrvsync_count;
extern long long adxm_safe_loop_count;
extern volatile long long adxm_vsync_count;
extern volatile long long adxm_fs_count;
extern volatile long long adxm_mwidle_count;
extern long long adxm_usridle_count;
extern volatile int adxm_safe_thid;
extern volatile int adxm_usrvsync_thid;
extern volatile int adxm_vsync_thid;
extern volatile int adxm_fs_thid;
extern volatile int adxm_main_thid;
extern volatile int adxm_mwidle_thid;
extern volatile int adxm_usridle_thid;
extern volatile long long adxm_safe_exit_request;
extern volatile long long adxm_safe_exited;
extern volatile long long adxm_usrvsync_exit_request;
extern volatile long long adxm_usrvsync_exited;
extern volatile long long adxm_vsync_exit_request;
extern volatile long long adxm_vsync_exited;
extern volatile long long adxm_fs_exit_request;
extern volatile long long adxm_fs_exited;
extern volatile long long adxm_mwidle_exit_request;
extern volatile long long adxm_mwidle_exited;
extern volatile long long adxm_usridle_exit_request;
extern volatile long long adxm_usridle_exited;
extern int adxps2_server_busy;
extern unsigned short adxm_fs_bgcolor;
extern volatile int adxm_mwidle_slept;
extern char adxm_safe_stack[];
extern char adxm_usrvsync_stack[];
extern char adxm_vsync_stack[];
extern char adxm_fs_stack[];
extern char adxm_mwidle_stack[];
extern char adxm_usridle_stack[];
extern int adxm_lock_saved_prio;
extern int adxm_lock_thid;
extern int adxm_main_init_prio;
extern char text_1060102_Internal_Error_adxm_goto[];
extern char ADXM_UsrVsyncThread_Stack_pointe[];
extern char ADXM_UsrIdleThread_Stack_pointer[];
extern AdxmCallback adxm_vsync_frame_cb;
extern AdxmCallback adxm_mwidle_sleep_cb;
extern char *volatile adxps2_build;

void adxm_WakeupThread(int threadId);
int adxm_ResumeThread(int threadId);
int adxm_SuspendThread(int threadId);
void adxm_SleepThread(void);
int adxm_IsSetupThrdEx(void);
void adxm_call_mwidle_sleep_cb(void);
void adxm_call_vsync_frame_cb(void);

extern volatile int adxt_vsync_cnt;
extern volatile int adxps2_exec_vint;
extern long long adxm_vint_cnt;
extern int (*adxm_old_cbf)(int arg);
void adxm_ShutdownMwIdleThrd(void);
void adxm_ShutdownVsyncThrd(void);
void adxm_ShutdownFsThrd(void);
void adxm_ShutdownSafeThrd(void);

void _adxm_lock(void *obj);

void _adxm_unlock(void *obj);

void adxm_goto_svr_border(int threadId, int priority);

void adxm_goto_mwidle_border(void *obj);

void adxm_goto_usridle_border(void *obj);

void adxm_safe_trap(void);

void adxm_safe_proc(void *arg);

#define ADXM_SET_BUSY(flag) do { (flag) = 1; } while (0)

void adxm_usrvsync_proc(void *arg);

void adxm_vsync_proc(void *arg);

void adxm_fs_proc(void *arg);

void adxm_mwidle_thrd(void *arg);

void adxm_usridle_thrd(void *arg);

void adxm_iWakeupThread(int threadId);

void adxm_WakeupThread(int threadId);

void adxm_SleepThread(void);

int adxm_ResumeThread(int threadId);

int adxm_SuspendThread(int threadId);

void adxm_SetupSafeThrd(void);

void adxm_create_usrvsync_thrd(void *stack, int stackSize);

void adxm_SetupVsyncThrd(void);

void adxm_SetupFsThrd(void);

void adxm_SetupMwIdleThrd(void);

void adxm_create_usridle_thrd(void *stack, int stackSize);

int adxm_IsSetupThrdEx(void);

void ADXM_ExecSvrUsrVsync(void);

void ADXM_ExecSvrVsync(void);

void ADXM_ExecSvrFs(void);

void ADXM_ExecSvrMain(void);

void ADXM_ExecSvrMwIdle(void);

void ADXM_ExecSvrUsrIdle(void);

int ADXM_ExecSvrAll(void);

int ADXM_IsSetupThrd(void);

void ADXM_SetCbErr(SvmErrFunc func, void *obj);

void ADXM_SetupThrd(AdxmThreadPrm *tprm);

void adxm_ShutdownPreProcedure(void);

void ADXM_ShutdownThrd(void);

void adxm_delete_usridle_thrd(void);

void adxm_ShutdownMwIdleThrd(void);

void adxm_ShutdownVsyncThrd(void);

void adxm_ShutdownFsThrd(void);

void adxm_delete_usrvsync_thrd(void);

void adxm_ShutdownSafeThrd(void);

void ADXM_Lock(void);

void ADXM_Unlock(void);

int ADXM_GetLockLevel(void);


// src: DW4 src/cri/adxps2.c ADXPS2_ExecVint
int ADXPS2_ExecVint(int arg) {
    adxt_vsync_cnt += 1;
    if (adxps2_exec_vint == 0) {
        adxps2_exec_vint = 1;
        if (adxm_setup_count > 0) {
            if (adxm_vsync_busy != 1) {
                adxm_iWakeupThread(adxm_vsync_thid);
            }
            if (adxm_fs_busy != 1) {
                adxm_iWakeupThread(adxm_fs_thid);
            }
            if (adxm_IsSetupThrdEx() == 1 && adxm_usrvsync_busy != 1) {
                adxm_iWakeupThread(adxm_usrvsync_thid);
            }
            adxm_vint_cnt += 1;
        }
        SVM_ExecSvrVint();
        adxps2_exec_vint = 0;
    }
    if (adxm_old_cbf != 0) {
        return adxm_old_cbf(arg);
    }
    return 0;
}

int ADXM_ExecVint(int arg);

void ADXM_ExecMain(void);

void ADXPS2_ResumeIdleThrd(void);

void ADXPS2_WakeupMainThrd(void);

void ADXPS2_SleepMainThrd(void);

void ADXM_ExecVsyncFrame(void);

void ADXPS2_WaitVsync(void);

int ADXPS2_ExecServerEx(void);

void ADXPS2_SetupThrd(Adxps2ThreadPrm *prm);

void ADXPS2_ShutdownThrd(void);

void ADXPS2_ExecServerLocked(void);

void ADXPS2_Lock(void);

void ADXPS2_Unlock(void);

void ADXM_SetupThrdEx(AdxmThreadPrmEx *tprm);

void ADXM_ShutdownThrdEx(void);

void ADXM_SetCbUsrVsync(SvmSvrFunc func, void *object);

void ADXM_SetCbUsrIdle(SvmSvrFunc func, void *object);

void ADXM_GotoUsrIdleBdr(void);

void ADXM_SetCbVsyncFrame(void (*vsync_func)(void *), void *vsync_obj, void (*sleep_func)(void *), void *sleep_obj);

void adxm_call_vsync_frame_cb(void);

void adxm_call_mwidle_sleep_cb(void);
