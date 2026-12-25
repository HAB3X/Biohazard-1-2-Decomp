// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_00310048.c */
/* Sony's stopwatch service (libkernl's timer part), second half: setting a stopwatch's alarm, and turning clock
   ticks (147,456,000 a second) into seconds and back. The first half, and the records, are timer.c's.
   From Kingdom Hearts II's decomp (sh1ftmaker/kh2, MIT; its licence is in the LICENSE of this library's folder):
   src/sdk/libkernl_00310048.c (named by its address in that game). The functions below compile to the same bytes as
   Outbreak's, under Sony's names.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/timer_counter.h"

extern unsigned long __udivdi3(unsigned long a, unsigned long b);

/* Sets, changes or clears the alarm on one of the stopwatch service's stopwatches: when the stopwatch reaches the set
   reading, the service calls `handler`. SetTimerHandler (timer.c) calls it with interruptions held off;
   iSetTimerAlarm calls it to make time limits.
   In: `id`, the stopwatch's ticket; `schedule`, the reading in ticks (147,456,000 a second) at which to ring;
   `handler`, the function to call (0 clears the alarm); `arg`, a value handed to it.
   Out: KE_OK (0); KE_ILLEGAL_ID for a ticket that is not current; KE_BUSY when that stopwatch's alarm is running
   right now.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: KH2 src/sdk/libkernl_00310048.c iSetTimerHandler
int iSetTimerHandler(int id, u_long schedule, TimerHandler handler, void *arg)  {
    /* Find the stopwatch's record from the ticket (see COUNTER_OF). */
    Counter *p = COUNTER_OF(id);
    /* Step 1. Check the ticket: its low 10 bits must match the stopwatch's key. */
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != p->key)
        return KE_ILLEGAL_ID;
    /* Step 2. Refuse while its own alarm is running. */
    if (g_Timer.current == id)
        return KE_BUSY;
    /* Step 3. If it already has an alarm waiting, take that out of the waiting list. */
    if (p->flags & COUNTER_HANDLER)
        UnlinkAlarm(p);
    /* Step 4. Store the new function. None: the stopwatch has no alarm now. Otherwise store the time, the caller's
       data place (the value its part of the program needs to find its own data, so the alarm function can reach it)
       and the value, and if the stopwatch is running put the alarm in the waiting list. */
    p->handler = handler;
    if (handler == 0) {
        p->flags &= ~(unsigned int)COUNTER_HANDLER;
    } else {
        p->schedule = schedule;
        p->flags |= COUNTER_HANDLER;
        asm volatile("sw $gp,%0" : "=m"(p->gp) : : "memory");
        p->arg = arg;
        if (p->flags & COUNTER_RUNNING)
            InsertAlarm(p);
    }
    /* Step 5. Reset the chip's wake-up time for whichever alarm is now first. */
    SetNextComp(iGetTimerSystemTime());
    return KE_OK;
}

/* Turns a time in ticks into seconds and millionths of a second (147,456,000 ticks are one second). In: `clock`, the
   ticks; `sec`, `usec`, where to put the two parts (either may be left out). The web library's time-limit alarms
   (http_threads.c) call it to report how long they waited.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: KH2 src/sdk/libkernl_00310048.c TimerBusClock2USec
void TimerBusClock2USec(unsigned long clock, int *sec, int *usec)  {
    /* The whole seconds, then the ticks left over times a million over the ticks in a second. __udivdi3 is the
       compiler's helper for a 64-bit division. */
    int s = __udivdi3(clock, BUS_CLOCK);
    if (sec)
        *sec = s;
    if (usec)
        *usec = __udivdi3((clock - (unsigned long)(unsigned int)s * BUS_CLOCK) * 1000000, BUS_CLOCK);
}

/* Turns seconds and millionths of a second into ticks (147,456,000 ticks are one second). In: `s`, seconds; `u`,
   millionths. Out: the ticks. The web library calls it to turn its time limits into ticks when it connects, sends and
   receives (http_connect.c, http_transfer.c, http_gettime.c).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: KH2 src/sdk/libkernl_00310048.c TimerUSec2BusClock
unsigned long TimerUSec2BusClock(unsigned int s, unsigned int u)  {
    unsigned long x = (unsigned long)s * BUS_CLOCK;
    return x + __udivdi3((unsigned long)u * BUS_CLOCK, 1000000);
}

extern float __floatdisf(long);

/* Turns a length of time in ticks into a rate: how many times a second something that long would happen. In: `x`, the
   ticks. Out: times a second. Nothing in the game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: KH2 src/sdk/libkernl_00310048.c TimerBusClock2Freq
float TimerBusClock2Freq(unsigned long x)  {
    float d;
    float n = 147456000.0f;
    float r;
    /* Turn the ticks into a decimal number with __floatdisf (the compiler's helper that turns a whole number into a
       number with a fraction). It cannot take a count of half the largest number or more (it would read it as
       below zero), so such a count is halved first and doubled after; the halved count keeps its last digit, so the
       rounding comes out as for the full number. */
    if ((long)x >= 0)
        d = __floatdisf(x);
    else {
        d = __floatdisf((x & 1) | (x >> 1));
        d = d + d;
    }
    /* Divide the ticks in one second by it. */
    r = n / d;
    return r;
}
