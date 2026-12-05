/* CpInet: puts the calling thread to sleep for a number of ticks, woken by an alarm.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cpinet22.c. */
#include "mh1/types.h"

int GetThreadId();

int SetAlarm();

int SleepThread();

int CancelWakeupThread();

void al_cbfunc();

void CpInetDelayThread();

// src: MH1 0x00237900
void CpInetDelayThread(ms)
int ms;  {
    int id;

    id = GetThreadId();
    SetAlarm(ms & 0xFFFF, al_cbfunc, &id);
    SleepThread();
    CancelWakeupThread(id);
}
