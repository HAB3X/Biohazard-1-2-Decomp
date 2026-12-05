// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxm_border_request adxm_goto_border_flag
#define adxm_usridle_exit_request adxm_usridle_loop
#define adxm_usridle_exited adxm_usridle_exit
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern volatile int adxm_border_request;

extern volatile int adxm_usridle_busy;

extern long long adxm_usridle_count;

extern volatile long long adxm_usridle_exit_request;

extern volatile long long adxm_usridle_exited;

void adxm_SleepThread(void);

#define ADXM_SET_BUSY(flag) do { (flag) = 1; } while (0)

// src: DW4 src/cri/adxps2.c adxm_usridle_thrd
void adxm_usridle_thrd(void *arg)  {
    int busy;
    while (adxm_usridle_exit_request == 0) {
        adxm_usridle_count++;
        ADXM_SET_BUSY(adxm_usridle_busy);
        busy = SVM_ExecSvrUsrIdle();
        adxm_usridle_busy = 0;
        if (adxm_border_request == 1) {
            adxm_border_request = 0;
            adxm_SleepThread();
        }
        if (busy == 0) {
            adxm_SleepThread();
        }
    }
    adxm_usridle_exited = 1;
    ExitDeleteThread();
}

void adxm_SleepThread(void);

extern long long adxm_mwidle_cnt;
extern volatile int adxm_mwidleproc_exec_flag;
extern volatile long long adxm_mwidle_loop, adxm_mwidle_exit;
extern volatile int adxm_id_usridle;
int SVM_ExecSvrMwIdle(void);
int adxm_IsSetupThrdEx(void);
int adxm_ResumeThread(int threadId);
void adxm_WakeupThread(int threadId);

/* The middleware idle thread: runs SVM's idle server, and wakes the user idle thread when there is nothing to do. */
void adxm_mwidle_proc(void *arg)  {
    int busy;
    while (adxm_mwidle_loop == 0) {
        adxm_mwidle_cnt++;
        ADXM_SET_BUSY(adxm_mwidleproc_exec_flag);
        busy = SVM_ExecSvrMwIdle();
        adxm_mwidleproc_exec_flag = 0;
        if (adxm_border_request == 1) {
            adxm_border_request = 0;
            adxm_SleepThread();
        }
        if (busy == 0) {
            if (adxm_IsSetupThrdEx() == 1) {
                if (adxm_ResumeThread(adxm_id_usridle) == adxm_id_usridle) {
                    adxm_WakeupThread(adxm_id_usridle);
                }
            }
            adxm_SleepThread();
        }
    }
    adxm_mwidle_exit = 1;
    ExitDeleteThread();
}
