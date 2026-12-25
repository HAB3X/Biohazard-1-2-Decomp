// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_ResumeThread.c */
/* CRI ADX on the PS2: resuming a thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libkernl/eekernel.h"

/* Lets a job that was put on hold carry on, if it is on hold. Out: the system's result, 0 when there was nothing to
   do.
   The lock and handover code uses it (adxm_lock, adxm_goto_svr_border, ADXPS2_ResumeIdleThrd and others).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c adxm_ResumeThread
int adxm_ResumeThread(int threadId) {
    struct ThreadParam status;
    int result = 0;
    if (threadId != 0) {
        ReferThreadStatus(threadId, &status);
        if (status.status == THREAD_SUSPENDED || status.status == THREAD_WAIT_SUSPENDED) {
            result = ResumeThread(threadId);
        }
    }
    return result;
}
