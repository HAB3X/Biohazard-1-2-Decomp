// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timeralarm_0_AlarmHandler.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/timeralarm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef struct Alarm {
    struct Alarm *next;
    volatile int counter;
    AlarmCallback callback;
    void *arg;
} Alarm;

#define ALARM_ID(a, counter) (((int)(a) << 4) | ((counter) & 0xfe) | 1)

extern Alarm *freeAlarms;

/* Runs when an alarm's time is up. It calls the function that was given when the alarm was set.
   In: `counter`, the alarm's stopwatch; `schedule`, when it was due; `actual`, when it rang; `alarm`, the alarm's
   record.
   Out: what the stopwatch service should do next. -1: the alarm is finished and its stopwatch can go back. Any other
   number: ring again after that many ticks.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timeralarm.c AlarmHandler
int AlarmHandler(int counter, int schedule, int actual, Alarm *alarm)  {
    int next;
    /* Step 1. Call the alarm's function. */
    next = alarm->callback(ALARM_ID(alarm, counter), schedule, actual, alarm->arg);
    /* Step 2. It answered 0, "do not ring again": put the alarm's record back on the free list. */
    if (next == 0) {
        alarm->next = freeAlarms;
        freeAlarms = alarm;
        alarm->counter = 0;
        return -1;
    }
    return next;
}
