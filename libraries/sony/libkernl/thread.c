// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > thread.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libkernl/thread.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define sceTimerUSec2BusClock TimerUSec2BusClock
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

typedef unsigned int u_int;

#define STATUS_EIE 0x10000
#define DELAY_ERROR_INTERRUPTS_DISABLED 0x80008008
#define DELAY_ERROR_NO_SEMAPHORE 0x80008003

int _DelayThreadHandler(int id, int scheduled, int actual, void *sema);

extern char D_0021A5C0[];

/* Makes the calling job wait for a set time while the rest of the program carries on. Example: the disc library uses
   it to wait a moment before asking the drive again whether it has finished.
   In: `usec`, how long, in millionths of a second.
   Out: 0 after the wait. An error number when interruptions are off (the wait could never end), when no lock could be
   made, or when no alarm was free.
   The disc library calls it while it waits for the drive (sceCdSync, sceCdSyncS).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/thread.c DelayThread
int DelayThread(u_int usec)  {
    struct SemaParam param;
    u_int stat;
    int sema;
    int ret;
    /* Step 1. Refuse when interruptions are off: the alarm that ends the wait could never ring. */
    __asm__ volatile("mfc0 %0, $12" : "=r"(stat));
    if (!(stat & STATUS_EIE)) return DELAY_ERROR_INTERRUPTS_DISABLED;
    /* Step 2. Make a lock that starts out taken. */
    param.maxCount = 1;
    param.option = (u_int)D_0021A5C0 /* "DelayThread" */;
    param.initCount = 0;
    sema = CreateSema(&param);
    if (sema < 0) return DELAY_ERROR_NO_SEMAPHORE;
    /* Step 3. Set an alarm for the wanted time. When it rings, _DelayThreadHandler frees the lock. If the alarm cannot
       be set, delete the lock and give up. */
    ret = SetTimerAlarm(sceTimerUSec2BusClock(0, usec), _DelayThreadHandler, (void *)sema);
    if (ret < 0) {
        DeleteSema(sema);
        return ret;
    }
    /* Step 4. Wait for the lock. This job sleeps here until the alarm rings. */
    WaitSema(sema);
    /* Step 5. The wait is over: delete the lock. */
    DeleteSema(sema);
    return 0;
}

/* Runs when DelayThread's alarm rings. It frees the lock the waiting job is sleeping on, which wakes the job.
   In: `sema`, the lock; the rest is not used. Out: 0, which tells the stopwatch service not to ring again.
   DelayThread sets it as its alarm.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/thread.c _DelayThreadHandler
int _DelayThreadHandler(int id, int scheduled, int actual, void *sema)  {
    /* Free the lock. */
    iSignalSema((int)sema);
    /* End of an interruption handler: allow interruptions again. */
    __asm__("sync");
    __asm__("ei");
    return 0;
}
