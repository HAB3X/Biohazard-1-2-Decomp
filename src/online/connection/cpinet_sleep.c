/* BOTH GAMES | online > connection > cpinet_sleep.c */
/* CpInet: puts the calling thread to sleep for a number of ticks, woken by an alarm.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet22.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "system.h"
#include "dnas2.h"
#include "cpinet_sleep_decls.h"
#include "cpinet_sleep_externs.h"
void interrupt_wakeup_thread_or_defer_current_thread_candidate(int thread);



/* al_cbfunc: the alarm that ends a wait started by CpInetDelayThread, below. The console calls it when the time is
   up; it wakes the sleeping job and lets the console's interruptions (signals from the hardware, such as this
   alarm, that break into what the processor is doing) through again. In: alarm and ticks, the alarm's number and time
   (not used); arg, where the sleeping job's number is kept.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002378D0
void al_cbfunc(int alarm, unsigned short ticks, int *arg) {
    interrupt_wakeup_thread_or_defer_current_thread_candidate(*arg);
    SYNC_EI();
}

/* CpInetDelayThread: makes the network code wait for a short time without holding the rest of the game up (CpInet:
   network layer). The game runs several jobs side by side ("threads"). This sets an alarm, puts the calling job to
   sleep until the alarm wakes it, and clears any wake-up call left over. In: ms, how long, in the alarm clock's ticks
   (lines the TV draws), 65,535 at most.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00237900
void CpInetDelayThread(int ms) {
    int id;

    id = GetThreadId();
    SetAlarm(ms & 0xFFFF, al_cbfunc, &id);
    SleepThread();
    CancelWakeupThread(id);
}
