// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_ExecVint.c */
/* CRI ADX on the PS2: the vertical blank interrupt.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxm_fs_thid adxm_id_fs
#define adxm_setup_count adxm_init_level
#define adxm_usrvsync_thid adxm_id_usrvsync
#define adxm_vsync_busy adxm_vsyncproc_exec_flag
#include "cri/adx_ps2.h"

extern int adxm_setup_count;
extern volatile int adxm_vsync_busy;
extern volatile int adxm_fs_busy;
extern volatile int adxm_usrvsync_busy;
extern volatile int adxm_usrvsync_thid;
extern volatile int adxm_vsync_thid;
extern volatile int adxm_fs_thid;
extern volatile int adxt_vsync_cnt;
extern volatile int adxps2_exec_vint;
extern long long adxm_vint_cnt;
extern int (*adxm_old_cbf)(int arg);

int adxm_IsSetupThrdEx(void);
void adxm_iWakeupThread(int threadId);

/* Runs at every screen refresh as an interrupt handler: a function the console runs the moment the refresh happens,
   in between the other jobs' work. It wakes the library's screen-refresh job, file job and (if there is one) the
   game's screen-refresh job, unless each is still busy from last time; runs the rounds stored for the refresh itself;
   then calls whatever function was set to run at the refresh before the library's. Out: that function's answer, or 0.
   ADXM_ExecVint passes the game's screen-refresh call on to it, 60 times a second.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXPS2_ExecVint
int ADXPS2_ExecVint(int arg) {
    /* Step 1. Count the refresh; the rest runs only when the last refresh's work has finished. */
    adxt_vsync_cnt += 1;
    if (adxps2_exec_vint == 0) {
        adxps2_exec_vint = 1;
        /* Step 2. With the jobs set up, wake each one that is not still busy. */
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
        /* Step 3. Run the rounds stored for the refresh itself. */
        SVM_ExecSvrVint();
        adxps2_exec_vint = 0;
    }
    /* Step 4. Pass the refresh on to the function that was set before the library's. */
    if (adxm_old_cbf != 0) {
        return adxm_old_cbf(arg);
    }
    return 0;
}
