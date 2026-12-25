// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_delete_usrvsync_thrd.c */
/* CRI ADX on the PS2: ending the user vertical sync thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxm_usrvsync_thid adxm_id_usrvsync
#include "sdk/libkernl/eekernel.h"

extern volatile int adxm_usrvsync_thid;
extern volatile long long adxm_usrvsync_exit_request;
extern volatile long long adxm_usrvsync_exited;

/* Stops the job that runs the game's screen-refresh functions: sets its "stop" mark and keeps waking it, at a high
   priority, until it reports it has ended.
   ADXM_ShutdownThrdEx calls it, and no code in either game calls that.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c adxm_delete_usrvsync_thrd
void adxm_delete_usrvsync_thrd(void) {
    while (adxm_usrvsync_exited == 0) {
        adxm_usrvsync_exit_request = 1;
        ChangeThreadPriority(adxm_usrvsync_thid, 1);
        WakeupThread(adxm_usrvsync_thid);
        ResumeThread(adxm_usrvsync_thid);
    }
    adxm_usrvsync_exited = 0;
    adxm_usrvsync_exit_request = 0;
    adxm_usrvsync_thid = 0;
}
