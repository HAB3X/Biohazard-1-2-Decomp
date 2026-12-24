// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_WakeupThread.c */
/* CRI ADX on the PS2: waking a thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libkernl/eekernel.h"

/* Wakes a job, if it is asleep.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c adxm_WakeupThread
void adxm_WakeupThread(int threadId) {
    struct ThreadParam status;
    if (threadId != 0) {
        ReferThreadStatus(threadId, &status);
        if (status.status == THREAD_WAITING || status.status == THREAD_WAIT_SUSPENDED) {
            WakeupThread(threadId);
        }
    }
}
