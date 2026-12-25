// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timeralarm_0_iReleaseTimerAlarm.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/timeralarm.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"
#define KE_ILLEGAL_ID 0x80008002

typedef struct Alarm {
    struct Alarm *next;
    volatile int counter;
    AlarmCallback callback;
    void *arg;
} Alarm;

#define ALARM_OF(id) ((Alarm *)(((unsigned int)(id) >> 8) << 4))

extern Alarm *freeAlarms;

/* Cancels an alarm before it rings. This is ReleaseTimerAlarm in the form for signal handlers, where interruptions are
   already off.
   In: `id`, the alarm's ticket. Out: 0 when cancelled, KE_ILLEGAL_ID for a bad ticket, KE_BUSY when the alarm is
   ringing right now.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timeralarm.c iReleaseTimerAlarm
int iReleaseTimerAlarm(int id)  {
    Alarm *alarm;
    int result;
    /* Find the alarm's record and check the ticket against it. */
    alarm = ALARM_OF(id);
    if (id < 0 || ((id ^ alarm->counter) & 0xff) != 0) return KE_ILLEGAL_ID;
    /* Hand back the stopwatch. If that worked, put the record on the free list. */
    result = iFreeTimerCounter(alarm->counter);
    if (result == 0) {
        alarm->next = freeAlarms;
        freeAlarms = alarm;
        alarm->counter = 0;
    }
    return result;
}
