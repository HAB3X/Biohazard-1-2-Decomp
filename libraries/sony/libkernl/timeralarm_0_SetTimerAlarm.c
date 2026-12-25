// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timeralarm_0_SetTimerAlarm.c */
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

/* Sets an alarm: after a set time, the service calls a function once. This is how the program puts a time limit on a
   slow job. Example: the web library sets one each time it waits for a server.
   In: `clocks`, how long, in ticks (147,456,000 are one second); `callback`, the function; `arg`, a value handed to
   it.
   Out: a ticket for the alarm (to cancel it with). An error number when no function was given, all 64 alarms are in
   use, or no stopwatch is free.
   The web library and the online check (dnasnet_StartTimeout) call it to set a time limit on waiting for a server;
   DelayThread uses it for its waits.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timeralarm.c SetTimerAlarm
int SetTimerAlarm(u_long clocks, AlarmCallback callback, void *arg)  {
    Alarm *alarm;
    Alarm *head;
    int counter;
    int intr;
    /* Step 1. An alarm with no function is no use. */
    if (callback == 0) return KE_ILLEGAL_HANDLER;
    /* Step 2. Hold off interruptions and take an alarm record from the free list. None free: give up. */
    intr = DIntr();
    head = freeAlarms;
    if (head) freeAlarms = head->next;
    alarm = head;
    if (alarm == 0) {
        if (intr) EIntr();
        return KE_NO_ALARM;
    }
    /* Step 3. Borrow a stopwatch. None free: put the record back and give up. */
    counter = AllocTimerCounter();
    if (counter < 0) {
        alarm->next = freeAlarms;
        freeAlarms = alarm;
        alarm->counter = 0;
        if (intr) EIntr();
        return counter;
    }
    /* Step 4. Fill in the record, tell the stopwatch to call AlarmHandler when its time is up, and start it. */
    alarm->callback = callback;
    alarm->arg = arg;
    alarm->counter = counter;
    SetTimerHandler(counter, clocks, AlarmHandler, alarm);
    StartTimerCounter(counter);
    /* Step 5. Allow interruptions again and give the ticket. */
    if (intr) EIntr();
    return ALARM_ID(alarm, counter);
}
