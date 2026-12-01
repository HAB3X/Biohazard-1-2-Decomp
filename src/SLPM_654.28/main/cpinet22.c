/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/cpinet22.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"
int GetThreadId();
int SetAlarm();
int SleepThread();
int CancelWakeupThread();
void al_cbfunc();
void CpInetDelayThread();


// src: MH1 0x00237900
void CpInetDelayThread(ms)
int ms; {
    int id;

    id = GetThreadId();
    SetAlarm(ms & 0xFFFF, al_cbfunc, &id);
    SleepThread();
    CancelWakeupThread(id);
}
