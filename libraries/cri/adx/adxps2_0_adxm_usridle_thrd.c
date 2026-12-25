// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_usridle_thrd.c */
/* CRI ADX on the PS2: the two idle threads' functions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxm_border_request adxm_goto_border_flag
#define adxm_usridle_exit_request adxm_usridle_loop
#define adxm_usridle_exited adxm_usridle_exit
#include "sdk/libkernl/eekernel.h"
#include "cri/svm.h"

extern volatile int adxm_border_request;
extern volatile int adxm_usridle_busy;
extern volatile long long adxm_usridle_count;
extern volatile long long adxm_usridle_exit_request;
extern volatile long long adxm_usridle_exited;
extern volatile long long adxm_mwidle_cnt;
extern volatile int adxm_mwidleproc_exec_flag;
extern volatile long long adxm_mwidle_loop;
extern volatile long long adxm_mwidle_exit;
extern volatile int adxm_id_usridle;

void adxm_SleepThread(void);
int adxm_IsSetupThrdEx(void);
int adxm_ResumeThread(int threadId);
void adxm_WakeupThread(int threadId);

/* The whole life of the job that runs the game's idle functions. It runs them again and again, sleeping when they
   have nothing to do or when another job has asked it to stop at a handover point, until told to end.
   adxm_SetupUsrIdleThrd starts it as that job's work; that job is never made in either game.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c adxm_usridle_proc
void adxm_usridle_proc(void *arg) {
    int busy;
    while (adxm_usridle_exit_request == 0) {
        adxm_usridle_count++;
        adxm_usridle_busy = 1;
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

/* The whole life of the library's idle job. It runs the library's idle round again and again. When that has nothing
   to do, it wakes the game's idle job (if there is one) and sleeps; it also sleeps when asked to stop at a handover
   point.
   adxm_SetupMwIdleThrd starts it as the idle job's work.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void adxm_mwidle_proc(void *arg) {
    int busy;
    while (adxm_mwidle_loop == 0) {
        adxm_mwidle_cnt++;
        adxm_mwidleproc_exec_flag = 1;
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
