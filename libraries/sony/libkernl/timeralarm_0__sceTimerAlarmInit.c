// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timeralarm_0__sceTimerAlarmInit.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/timeralarm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"
#define TIMER_ALARMS 64

typedef struct Alarm {
    struct Alarm *next;
    volatile int counter;
    AlarmCallback callback;
    void *arg;
} Alarm;

extern Alarm timerAlarms[TIMER_ALARMS];

extern Alarm *freeAlarms;

/* Gets the alarm records ready at start-up: all of them free, chained into one list. InitTimer calls it. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timeralarm.c _InitAlarm
int _InitAlarm(void)  {
    int i;
    /* Each record points at the next; the last points at nothing. */
    freeAlarms = timerAlarms;
    for (i = TIMER_ALARMS - 1; i >= 0; i--) timerAlarms[i].next = &timerAlarms[i + 1];
    timerAlarms[TIMER_ALARMS - 1].next = 0;
    return 0;
}
