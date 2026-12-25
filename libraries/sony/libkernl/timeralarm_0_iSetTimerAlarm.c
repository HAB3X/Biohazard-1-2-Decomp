// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timeralarm_0_iSetTimerAlarm.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/timeralarm.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef unsigned long u_long;

#define KE_NO_ALARM 0x80008005
#define KE_ILLEGAL_HANDLER 0x80000016

typedef struct Alarm {
    struct Alarm *next;
    volatile int counter;
    AlarmCallback callback;
    void *arg;
} Alarm;

#define ALARM_ID(a, counter) (((int)(a) << 4) | ((counter) & 0xfe) | 1)

extern Alarm *freeAlarms;

int AlarmHandler(int counter, int schedule, int actual, Alarm *alarm);

/* Sets an alarm. This is SetTimerAlarm in the form for signal handlers, where interruptions are already off.
   In: `clocks`, how long, in ticks; `callback`, the function to call; `arg`, a value handed to it. Out: the alarm's
   ticket, or an error number.
   The request link calls it from inside its message handlers (_request_bind, _request_rdata) to try a reply again when
   the link is full.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timeralarm.c iSetTimerAlarm
int iSetTimerAlarm(u_long clocks, AlarmCallback callback, void *arg)  {
    Alarm *alarm;
    Alarm *head;
    int counter;
    /* Step 1. An alarm with no function is no use. */
    if (callback == 0) return KE_ILLEGAL_HANDLER;
    /* Step 2. Take an alarm record from the free list. None free: give up. */
    head = freeAlarms;
    if (head) freeAlarms = head->next;
    alarm = head;
    if (alarm == 0) return KE_NO_ALARM;
    /* Step 3. Borrow a stopwatch. None free: put the record back and give up. */
    counter = iAllocTimerCounter();
    if (counter < 0) {
        alarm->next = freeAlarms;
        freeAlarms = alarm;
        alarm->counter = 0;
        return counter;
    }
    /* Step 4. Fill in the record, tell the stopwatch to call AlarmHandler when its time is up, and start it. */
    alarm->callback = callback;
    alarm->arg = arg;
    alarm->counter = counter;
    iSetTimerHandler(counter, clocks, AlarmHandler, alarm);
    iStartTimerCounter(counter);
    return ALARM_ID(alarm, counter);
}
