// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timer.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/timer.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"
#include "sdk/libkernl/timer_counter.h"

#define T2_COUNT (*(volatile unsigned int *)0x10001000)
#define T2_MODE (*(volatile unsigned int *)0x10001010)
#define T2_COUNT_KSEG1 0xb0001000
#define T2_MODE_KSEG1 0xb0001010
#define T2_COMP_KSEG1 0xb0001020
#define T_MODE_CLKS 0x3U
#define T_MODE_CUE 0x80U
#define T_MODE_CMPE 0x100U
#define T_MODE_OVFE 0x200U
#define T_MODE_EQUF 0x400U
#define T_MODE_OVFF 0x800U
#define INTC_TIM2 11
#define BUS_CLOCKS_200_USEC (BUS_CLOCK * 200UL / 1000000)
#define PRESCALED(clocks, mode) ((clocks) >> (((mode) & T_MODE_CLKS) << 2))

int AddIntcHandler2(int cause, int (*handler)(int), int next, void *arg);

void SetT2(unsigned int addr, unsigned int value);

int cbTimerHandler(int cause, void *arg, void *addr);

extern Counter timerCounters[TIMER_COUNTERS];

void SetT2(unsigned int addr, unsigned int value);

/* Sets the number the console's counter chip ("timer 2", the chip behind the game's stopwatch service, see InitTimer)
   is counting from. The service uses it to start the count at zero. In: `count`, the number. Nothing comes back.
   InitTimer and EndTimer call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c SetT2_COUNT
void SetT2_COUNT(unsigned int count)  {
    /* Write the number to the chip through SetT2, which holds interruptions off while it writes. */
    SetT2(T2_COUNT_KSEG1, count);
}

/* Changes the settings of the console's counter chip (see InitTimer): how fast it counts, whether it is running, and
   which of its two signals (wrapped round to zero, reached the chosen number) it sends. In: `mode`, the new settings:
   one number in which each on-off place is one switch. Nothing comes back.
   The stopwatch service's own functions call it (InitTimer, EndTimer, SetNextComp and the clock start and stop).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c SetT2_MODE
void SetT2_MODE(unsigned int mode)  {
    /* Write the settings to the chip through SetT2, which holds interruptions off while it writes. */
    SetT2(T2_MODE_KSEG1, mode);
}

/* Sets the "chosen number" of the console's counter chip (see InitTimer): when the chip's count reaches it, the chip
   signals. This is how the stopwatch service asks to be woken at the moment the next alarm is due. In: `comp`, the
   number. Nothing comes back.
   InitTimer and SetNextComp call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c SetT2_COMP
void SetT2_COMP(unsigned int comp)  {
    /* Write the number to the chip through SetT2, which holds interruptions off while it writes. */
    SetT2(T2_COMP_KSEG1, comp);
}

/* Starts the console's stopwatch service. The player never sees it, but the game uses it to know how much real
   time has passed and to put a time limit on slow jobs. Example: when the online lobby asks a server for a page and
   the server never answers, a limit set through this service ends the wait with an error message.

   When: once, while the game starts up, before any of the game's own code (_InitSys calls it).
   In: `clock`, how fast the stopwatch ticks. The game picks the slowest of three speeds.
   Out: KE_OK (0), the stopwatch is running. KE_ERROR, it was started already and nothing changed. KE_NO_HANDLER,
   the console would not let the service listen for the stopwatch's signals.

   How: the console has a small counter chip ("timer 2") that counts up by itself. It wraps round to zero after
   65,535, so the service counts the wrap-rounds to keep time for as long as the game runs. On that one chip it
   offers 128 stopwatches ("counters") that parts of the program can borrow; each can ring an alarm at a chosen time.
   Words: libraries/README.md, "Words used in these comments".
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c InitTimer
int InitTimer(int clock)  {
    int i;          /* which stopwatch record the loop is on */
    int handler;    /* the ticket the console gives back when the service starts listening */
    int intr;       /* whether interruptions were allowed before we switched them off */
    int mode;       /* the counter chip's settings, read, changed and written back */

    /* Step 1. Refuse to start twice. A ticket of 0 or more says the service is already listening. */
    if (g_Timer.intcHandler >= 0) {
        return KE_ERROR;
    }

    /* Step 2. Start from nothing: the chip has not wrapped round yet, and no stopwatch is on loan. */
    g_Timer.overflows = 0;
    g_Timer.usedCounters = 0;

    /* Step 3. Wipe all 128 stopwatch records and chain them into one list of free ones, each record pointing at
       the next and the last pointing at nothing. Borrowing a stopwatch later just takes the first from this list. */
    memset(timerCounters, 0, sizeof(timerCounters));
    g_Timer.freeList = timerCounters;
    for (i = TIMER_COUNTERS - 1; i >= 0; i--) {
        timerCounters[i].next = &timerCounters[i + 1];
    }
    timerCounters[TIMER_COUNTERS - 1].next = 0;

    /* Step 4. Do the same for the list of free alarms (an alarm is a stopwatch that calls a function once when
       its time is up). */
    _InitAlarm();

    /* Step 5. Ask the console to run cbTimerHandler every time the counter chip signals. The chip signals when it
       wraps round to zero and when it reaches a chosen number; that signal (an "interrupt") breaks in on whatever
       the game is doing for a moment. If the console says no, give up. */
    handler = AddIntcHandler2(INTC_TIM2, (int (*)(int))cbTimerHandler, 0, 0);
    if (handler < 0) {
        return KE_NO_HANDLER;
    }
    g_Timer.intcHandler = handler;

    /* Step 6. Hold off all interruptions while the chip's settings are changed, so that a signal cannot arrive
       when they are half written. `intr` remembers whether they were allowed, for step 10. */
    intr = DIntr();

    /* Step 7. Work out the chip's new settings: keep what it has, swap in the speed that was asked for, and switch
       on both signals (wrapped round, and reached the chosen number). */
    mode = T2_MODE;
    mode = (mode & ~T_MODE_CLKS) | clock;
    mode |= T_MODE_OVFE | T_MODE_CMPE;

    /* Step 8. If the chip is not counting yet, set it going: clear any old signals it is still showing, start the
       count at zero, and put the chosen number at the very top (65,535) so the first signal is the wrap-round. If
       it is counting already, its count is left alone. */
    if (!(mode & T_MODE_CUE)) {
        mode |= T_MODE_OVFF | T_MODE_EQUF | T_MODE_CUE;
        SetT2_COUNT(0);
        SetT2_COMP(0xffff);
    }

    /* Step 9. Write the settings to the chip and tell the console to start passing its signals on. */
    SetT2_MODE(mode);
    EnableIntc(INTC_TIM2);

    /* Step 10. Allow interruptions again, but only if they were allowed when we came in. */
    if (intr) {
        EIntr();
    }

    /* The stopwatch is running. */
    return KE_OK;
}

/* Shuts the console's stopwatch service down (the opposite of InitTimer). The player never sees it; it would run when
   the game hands the console over to another program.

   What comes out: KE_OK (0) when the service is stopped. KE_ERROR when it was never started. KE_BUSY when some part of
   the program still has a stopwatch on loan, in which case nothing is changed.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c EndTimer
int EndTimer(void)  {
    int intr;
    /* Step 1. Nothing to stop if the service was never started. */
    if (g_Timer.intcHandler < 0) {
        return KE_ERROR;
    }
    /* Step 2. Refuse while any stopwatch is still on loan: its borrower would be left with a dead one. */
    if (g_Timer.usedCounters != 0) {
        return KE_BUSY;
    }
    /* Step 3. Hold off interruptions while the chip and the service's records are changed. */
    intr = DIntr();
    /* Step 4. Stop listening for the chip's signals. If that worked, tell the console to stop passing them on, clear
       any signal the chip is still showing (which also stops it counting), and put its count back to zero. */
    if (RemoveIntcHandler(INTC_TIM2, g_Timer.intcHandler) == 0) {
        DisableIntc(INTC_TIM2);
        SetT2_MODE(T_MODE_OVFF | T_MODE_EQUF);
        SetT2_COUNT(0);
    }
    /* Step 5. Forget how many times the chip wrapped round, and mark the service as not started. */
    g_Timer.overflows = 0;
    g_Timer.intcHandler = -1;
    /* Step 6. Allow interruptions again, if they were allowed when we came in. */
    if (intr) {
        EIntr();
    }
    return KE_OK;
}

/* Says how fast the stopwatch service's counter chip is set to tick: 0 for full speed, 1 for sixteen times slower, 2
   for 256 times slower. Code that turns the chip's count into real time needs to know. Out: that number, or KE_ERROR
   when the service has not been started.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c GetTimerPreScaleFactor
int GetTimerPreScaleFactor(void)  {
    /* The service is not running, so there is no speed to report. */
    if (g_Timer.intcHandler < 0) {
        return KE_ERROR;
    }
    /* The speed is kept in the lowest two switches of the chip's settings. */
    return T2_MODE & T_MODE_CLKS;
}

/* Sets the game's master clock running. The master clock is the stopwatch service's count of time since the game
   started; everything that measures time or sets a time limit reads it. The start-up code calls this once, right after
   InitTimer.

   What comes out: 1 when the clock was already running (nothing is changed), 0 when this call started it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c StartTimerSystemTime
int StartTimerSystemTime(void)  {
    /* Step 1. Hold off interruptions, and read the counter chip's settings. */
    int intr = DIntr();
    int mode = T2_MODE;
    /* Step 2. If the chip is already counting there is nothing to do: allow interruptions again and say so. */
    if (mode & T_MODE_CUE) {
        if (intr) {
            EIntr();
        }
        return 1;
    }
    /* Step 3. Switch the chip to "counting", leaving its two signal lights as they are. */
    SetT2_MODE((mode & ~(T_MODE_OVFF | T_MODE_EQUF)) | T_MODE_CUE);
    /* Step 4. Tell the chip when to signal next: at the moment the earliest waiting alarm is due. */
    SetNextComp(iGetTimerSystemTime());
    /* Step 5. Allow interruptions again, if they were allowed when we came in. */
    if (intr) {
        EIntr();
    }
    return 0;
}

/* Stops the game's master clock (see StartTimerSystemTime). While it is stopped no time passes for stopwatches and no
   alarm rings.

   What comes out: 1 when the clock was running and is now stopped, 0 when it was already stopped.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c StopTimerSystemTime
int StopTimerSystemTime(void)  {
    /* Step 1. Hold off interruptions, and read the counter chip's settings. */
    int intr = DIntr();
    int mode = T2_MODE;
    /* Step 2. If the chip is not counting there is nothing to do: allow interruptions again and say so. */
    if (!(mode & T_MODE_CUE)) {
        if (intr) {
            EIntr();
        }
        return 0;
    }
    /* Step 3. Switch "counting" off, leaving the signal lights as they are. */
    SetT2_MODE(mode & ~(T_MODE_OVFF | T_MODE_EQUF | T_MODE_CUE));
    /* Step 4. Allow interruptions again, if they were allowed when we came in. */
    if (intr) {
        EIntr();
    }
    return 1;
}

/* Tells the counter chip when to signal next, so that the stopwatch service is woken exactly when the earliest alarm
   is due. An alarm is a time limit some part of the program has set, such as the limit on waiting for a web server in
   the online lobby. The service runs this every time the list of waiting alarms changes.

   What goes in: `now`, the master clock's current reading. Nothing comes back.

   One detail: alarms due within 200 millionths of a second of each other are treated as one wake-up, and an alarm
   already due (or due sooner than that) is given 200 millionths of a second from now, so the chip is never asked to
   signal at a moment that has already passed.
   The service runs it whenever an alarm is added, rung or removed (iSetTimerHandler, cbTimerHandler, iStartTimerCounter
   and others).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c SetNextComp
void SetNextComp(u_long now)  {
    u_long first, next;
    long left;
    unsigned int mode;
    Counter *alarm = g_Timer.alarms;

    /* Step 1. If the service is in the middle of running an alarm right now, leave the chip alone; this function is
       called again when that alarm is finished. */
    if (g_Timer.current >= 0) {
        return;
    }
    /* Step 2. Read the chip's settings (they hold its speed). */
    mode = T2_MODE;
    /* Step 3. No alarms waiting: set the chosen number to zero and leave only the wrap-round signal to keep the clock
       going. */
    if (alarm == 0) {
        SetT2_COMP(0);
        SetT2_MODE(mode & ~T_MODE_OVFF);
        return;
    }
    /* Step 4. Work out when the earliest alarm is due. The list is kept in due order, so that is the first one. */
    first = alarm->schedule + alarm->base - alarm->count;
    alarm = alarm->next;
    /* Step 5. Look at the alarms after it. Each one due within 200 millionths of a second of the wake-up time so far
       is folded into the same wake-up; stop at the first that is not. */
    while (alarm) {
        next = alarm->schedule + alarm->base - alarm->count;
        if (next < first + BUS_CLOCKS_200_USEC) {
            first = next;
        } else {
            break;
        }
        alarm = alarm->next;
    }
    /* Step 6. How long from now until that wake-up. */
    left = first - now;
    /* Step 7. Too soon (or already past): ask the chip to signal 200 millionths of a second from its present count.
       Otherwise ask it to signal at the due time, scaled down to the chip's speed. */
    if (left < (long)BUS_CLOCKS_200_USEC) {
        SetT2_COMP(T2_COUNT + PRESCALED(BUS_CLOCKS_200_USEC, mode));
        SetT2_MODE(mode & ~T_MODE_OVFF);
    } else {
        SetT2_MODE(mode & ~T_MODE_OVFF);
        SetT2_COMP(PRESCALED(first, mode));
    }
    return;
}

/* Adds a stopwatch to the service's list of waiting alarms. The list is kept in the order the alarms are due, earliest
   first, so the service only ever has to look at the front. In: `alarm`, the stopwatch, whose due time is already set.
   Nothing comes back.
   iSetTimerHandler and iStartTimerCounter call it when an alarm is set or its stopwatch starts, and cbTimerHandler when
   an alarm asks to ring again. The web library's time limits and DelayThread are the alarms the game sets.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c InsertAlarm
void InsertAlarm(Counter *alarm)  {
    /* `prev` and `cur` walk along the list side by side; `due` is the moment this alarm should ring. */
    Counter *prev = 0;
    Counter *cur = g_Timer.alarms;
    u_long due = alarm->schedule + alarm->base - alarm->count;
    /* Step 1. Walk along the list past every alarm due at or before this one. (So of two alarms due at the same
       moment, the one added first rings first.) */
    while (cur != 0 && due >= cur->schedule + cur->base - cur->count) {
        prev = cur;
        cur = cur->next;
    }
    /* Step 2. Link the new alarm in between the two it belongs between. */
    alarm->prev = prev;
    alarm->next = cur;
    /* Step 3. Fix up the neighbour after it, if there is one. */
    if (cur != 0) {
        cur->prev = alarm;
    }
    /* Step 4. Fix up the neighbour before it; if there is none, the new alarm is now the front of the list. */
    if (prev != 0) {
        prev->next = alarm;
    } else {
        g_Timer.alarms = alarm;
    }
}

/* Takes a stopwatch out of the service's list of waiting alarms, for example because it has rung or was cancelled. In:
   `alarm`, the stopwatch. Out: the alarm that came after it in the list (nothing, 0, when it was the last), so a
   caller walking the list can carry on from there.
   The service calls it when an alarm rings, is changed, or its stopwatch is stopped or handed back.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c UnlinkAlarm
Counter *UnlinkAlarm(Counter *alarm)  {
    /* Remember the one after it before the links are changed. */
    Counter *next = alarm->next;
    /* Step 1. Make the one before it point past it; if it was at the front, the next one becomes the front. */
    if (alarm->prev != 0) {
        alarm->prev->next = next;
    } else {
        g_Timer.alarms = next;
    }
    /* Step 2. Make the one after it point back past it. */
    if (next != 0) {
        next->prev = alarm->prev;
    }
    /* Step 3. Clear its own backward link. */
    alarm->prev = 0;
    return next;
}

/* Reads the game's master clock from inside the stopwatch service's own interruption handler (cbTimerHandler). Out: the
   time since the clock started, in ticks (see libraries/README.md, "Words used in these comments").

   The counter chip only counts to 65,535, so the service keeps a tally of how many times it has wrapped round. This
   reading also does the tallying: if the chip's "wrapped round" light is on, it adds one to the tally and puts the
   light out.
   Only cbTimerHandler calls it.
   Name: worked out from what it does (a helper inside Sony's timer code).
   Games: Both games.
   Versions: Japanese. */
static inline u_long serviceSystemTime(void) {
    /* Step 1. Read the chip's count and its settings. */
    unsigned int count = T2_COUNT;
    unsigned int mode = T2_MODE;

    /* Step 2. The "wrapped round" light is on: count the wrap, put the light out, and read the count again (it has
       started over). */
    if (mode & T_MODE_OVFF) {
        g_Timer.overflows++;
        SetT2_MODE(mode & ~T_MODE_EQUF);
        count = T2_COUNT;
    }
    /* Step 3. Join the tally and the count into one number, and scale it up by the chip's speed so the answer is in
       ticks whatever the speed. */
    return ((g_Timer.overflows << 16) | count) << ((mode & T_MODE_CLKS) * 4);
}

/* The stopwatch service's interruption handler: the console runs it every time the counter chip signals, breaking in on
   whatever the game was doing. It is what makes alarms ring. An alarm is a time limit some part of the program set;
   "ringing" is calling the function that was given with it. For example, when the online lobby has waited too long
   for a web server, this is where that wait is ended.

   What goes in: `cause` and `arg` are not used; `addr` is where the game was when the signal broke in, and is passed
   on to the alarm's function. What comes out: always 0.

   Step map: (1) if the chip says the chosen moment has come, ring every alarm that is due, in order; (2) set the chip
   for the next alarm; (3) tidy up and go back to the game.
   InitTimer registers it with the console; the console runs it each time the counter chip signals.
   Name: Sony's, from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libkernl/libkernl_21.c cbTimerHandler
int cbTimerHandler(int cause, void *arg, void *addr) {
    Counter *alarm, *next;
    u_long now, due, again;

    /* Step 1. Only when the "reached the chosen number" light is on can an alarm be due. (The handler also runs for a
       plain wrap-round, which only needs counting.) */
    if (T2_MODE & T_MODE_EQUF) {
        alarm = g_Timer.alarms;
        while (alarm) {
            /* Step 1a. When is the front alarm due, and what time is it now? If it is not due yet, no later one is
               either: stop. */
            due = alarm->schedule + alarm->base - alarm->count;
            now = serviceSystemTime();
            if (now < due) {
                break;
            }
            /* Step 1b. Take it off the waiting list, work out how long its stopwatch has run, and note that this is
               the alarm being rung (so nobody can cancel or reuse it halfway). */
            next = UnlinkAlarm(alarm);
            now = now + alarm->count - alarm->base;
            g_Timer.current = COUNTER_ID(alarm);
            /* Step 1c. Ring it: call the function that was set with the alarm. That function belongs to another part
               of the program, so that part's data place (the value it needs to find its own data) is loaded first. */
            {
                /* Code note: C cannot load that value itself, so one processor instruction does it. */
                __asm__ volatile("lw $gp, %0" : : "m"(alarm->gp));
                again = alarm->handler(COUNTER_ID(alarm), alarm->schedule, now, alarm->arg, addr);
            }
            /* Step 1d. The function's answer says what to do with the alarm next. 0: keep the stopwatch but ring no
               more. -1: the stopwatch is finished, put it back on the free list. Any other number: ring again after
               that many ticks (at least 0x3999, about 100 millionths of a second, so a too-small number cannot flood
               the console), and put it back in the waiting list. */
            if (again == 0) {
                alarm->flags &= ~COUNTER_HANDLER;
            } else if (again == -1) {
                alarm->next = g_Timer.freeList;
                g_Timer.freeList = alarm;
                alarm->flags = 0;
                alarm->key = 0;
            } else {
                if (again < 0x3999) {
                    again = 0x3999;
                }
                alarm->schedule += again;
                InsertAlarm(alarm);
            }
            /* Step 1e. Go on to the alarm that was next in the list. */
            alarm = next;
        }
    }
    /* Step 2. No alarm is being rung any more. Set the chip for whichever alarm is due next. */
    g_Timer.current = -1;
    SetNextComp(serviceSystemTime());
    /* Step 3. Read the clock once more so that a wrap-round that happened during all this is counted, then switch
       interruptions back on and return to the game. */
    serviceSystemTime();
    /* Code note: the processor's own instructions for the end of an interruption handler: wait until every write has
       landed, then allow interruptions again. */
    __asm__ volatile("sync\n\tei");
    return 0;
}

#ifdef NON_MATCHING /* readSystemTime: used only by the two drafts below */
/* Reads the game's master clock: the time since the stopwatch service started. Out: the time in ticks (147,456,000
   ticks are one second).

   It joins the counter chip's count with the service's tally of how many times the chip has wrapped round (see
   serviceSystemTime). Unlike that function it changes nothing: if the chip has wrapped but the tally has not caught up
   yet, it allows for the wrap in its answer and leaves the tallying to the interruption handler.
   Code note: in the original, iGetTimerSystemTime and GetTimerSystemTime below are written by hand in the processor's
   own instructions. This C and theirs (the "drafts" of the #ifdef line) only describe what they do; the build uses
   the original's code.
   iGetTimerSystemTime and GetTimerSystemTime call it.
   Name: worked out from what it does (a helper inside Sony's timer code).
   Games: Both games.
   Versions: Japanese. */
static inline u_long readSystemTime(void) {
    /* Step 1. Read the chip's count, its settings, and the tally of wrap-rounds. */
    u_long now = T2_COUNT;      /* timer 2's count */
    unsigned int mode = T2_MODE;  /* timer 2's settings */
    u_long high = g_Timer.overflows;
    int shift;

    /* Step 2. The "wrapped round" light is on, so the tally is one behind: read the count again and use the tally plus
       one. */
    if (mode & 0x800) {                              /* it overflowed since the last interrupt */
        now = T2_COUNT;
        high++;
    }
    /* Step 3. Find the chip's speed (0, 1 or 2) and turn it into how far the answer must be scaled up: by 1, by 16 or
       by 256. */
    mode &= 3;
    shift = mode != 0 ? 2 : 0;
    /* Step 4. Join tally and count into one number and scale it up to ticks. */
    now |= high << 16;
    return now << (shift << mode);
}
#endif

#ifdef NON_MATCHING /* iGetTimerSystemTime: hand-written assembly in the original (counted as assembly: HAND_WRITTEN in
   tools/functions.py). Code note: its last step is laid out in a way the compiler never produces from C, so this C
   only describes it. */
/* Gives the game's master clock reading: the time since the stopwatch service started, in ticks (147,456,000 a
   second). This is the form that may be called from inside an interruption handler, where interruptions are already
   held off. Out: the time.
   The service's own functions call it (iSetTimerHandler, SetTimerCount, iGetTimerCount and others).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c iGetTimerSystemTime
u_long iGetTimerSystemTime(void)  {
    /* All the work is in readSystemTime. */
    return readSystemTime();
}
#endif

#ifdef NON_MATCHING /* GetTimerSystemTime: hand-written assembly, as iGetTimerSystemTime (the same block of registers
   between DIntr and EIntr); counted as assembly. Code note: the C below only describes it; built, it comes out 37
   processor steps long where the original has 31. */
/* Gives the game's master clock reading: how long it has been since the stopwatch service started (see InitTimer). Any
   code that wants to know how much real time has passed reads it twice and takes the difference. Out: the time in
   ticks; 147,456,000 ticks are one second.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c GetTimerSystemTime
u_long GetTimerSystemTime(void)  {
    u_long now;
    /* Hold off interruptions so the reading cannot be disturbed halfway, take it, and allow them again if they were
       allowed before. */
    int intr = DIntr();
    now = readSystemTime();
    if (intr) EIntr();
    return now;
}
#endif

/* Lends out one of the stopwatch service's 128 stopwatches (see InitTimer). A part of the program borrows one to time
   something or to set a time limit; the web library, for instance, borrows one for each wait on a server. This is the
   form for use inside an interruption handler (code that runs the moment hardware breaks in), where interruptions are
   already held off.

   What comes out: a ticket number for the stopwatch, to be shown on every later call about it. KE_NO_COUNTER when all
   128 are on loan.
   AllocTimerCounter and iSetTimerAlarm call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c iAllocTimerCounter
int iAllocTimerCounter(void)  {
    /* Step 1. Take the first stopwatch on the free list. No free one: say so. */
    Counter *c = g_Timer.freeList;
    if (c == 0) {
        return KE_NO_COUNTER;
    }
    /* Step 2. Count it as on loan and take it off the free list. */
    g_Timer.usedCounters++;
    g_Timer.freeList = c->next;
    /* Step 3. Start it clean: no alarm function, not running, no time counted. */
    c->handler = 0;
    c->flags = 0;
    c->count = 0;
    /* Step 4. Give it a fresh serial number. The ticket is the stopwatch's place in memory joined with this serial
       number, so a ticket left over from an earlier loan of the same stopwatch no longer fits and is refused. */
    g_Timer.uniqueKey++;
    c->key = ((g_Timer.uniqueKey << 1) & 0x3fe) | 1;
    return COUNTER_ID(c);
}

/* Lends out one of the stopwatch service's stopwatches (see iAllocTimerCounter, which does the work). This is the form
   for ordinary code. Out: the stopwatch's ticket number, or KE_NO_COUNTER when all 128 are on loan.
   SetTimerAlarm calls it each time the game sets an alarm (the web library's time limits, DelayThread).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c AllocTimerCounter
int AllocTimerCounter(void)  {
    int intr;
    int id;
    /* Hold off interruptions, borrow the stopwatch, and allow interruptions again if they were allowed before. */
    intr = DIntr();
    id = iAllocTimerCounter();
    if (intr != 0) {
        EIntr();
    }
    return id;
}

/* Hands a borrowed stopwatch back to the stopwatch service, so it can be lent again. Form for use inside a signal
   handler. In: `id`, the stopwatch's ticket.

   What comes out: KE_OK (0) when handed back. KE_ILLEGAL_ID when the ticket is not a current one. KE_BUSY when this
   stopwatch's alarm is being rung at this very moment.
   FreeTimerCounter and iReleaseTimerAlarm call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c iFreeTimerCounter
int iFreeTimerCounter(int id)  {
    /* Find the stopwatch's record from the ticket. */
    Counter *c = COUNTER_OF(id);
    /* Step 1. Check the ticket: it must not be negative, and its serial number must match the record's. */
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key) return KE_ILLEGAL_ID;
    /* Step 2. It cannot be handed back while its own alarm function is running. */
    if (g_Timer.current == id) return KE_BUSY;
    /* Step 3. If it has an alarm waiting, take that out of the waiting list. */
    if (c->flags & COUNTER_HANDLER) UnlinkAlarm(c);
    /* Step 4. Wipe its serial number (so the old ticket stops working), put it at the front of the free list, and
       count one fewer on loan. */
    c->key = 0;
    c->flags = 0;
    c->next = g_Timer.freeList;
    g_Timer.freeList = c;
    g_Timer.usedCounters--;
    return KE_OK;
}

/* Hands a borrowed stopwatch back to the stopwatch service (see iFreeTimerCounter, which does the work). Form for
   ordinary code. In: `id`, the ticket. Out: KE_OK, KE_ILLEGAL_ID or KE_BUSY as there.
   ReleaseTimerAlarm calls it when an alarm is cancelled or done.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c FreeTimerCounter
int FreeTimerCounter(int id)  {
    int intr;
    int result;
    /* Hold off interruptions, hand it back, and allow interruptions again if they were allowed before. */
    intr = DIntr();
    result = iFreeTimerCounter(id);
    if (intr != 0) {
        EIntr();
    }
    return result;
}

/* Says how many of the service's 128 stopwatches are on loan and how many are free. Form for use inside a signal
   handler. In: `used` and `unused`, where to put the two numbers (either may be left out). Out: KE_OK, or KE_ERROR
   when the service has not been started.
   Only GetTimerUsedUnusedCounters calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c iGetTimerUsedUnusedCounters
int iGetTimerUsedUnusedCounters(int *used, int *unused)  {
    /* The service is not running: nothing to report. */
    if (g_Timer.intcHandler < 0) return KE_ERROR;
    /* Fill in whichever of the two numbers was asked for. */
    if (used) *used = g_Timer.usedCounters;
    if (unused) *unused = TIMER_COUNTERS - g_Timer.usedCounters;
    return KE_OK;
}

/* Says how many of the service's 128 stopwatches are on loan and how many are free (see iGetTimerUsedUnusedCounters).
   Form for ordinary code. In: `used` and `unused`, where to put the two numbers (either may be left out). Out: KE_OK,
   or KE_ERROR when the service has not been started.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c GetTimerUsedUnusedCounters
int GetTimerUsedUnusedCounters(int *used, int *unused)  {
    int intr;
    int result;
    /* Hold off interruptions, read the two numbers, and allow interruptions again if they were allowed before. */
    intr = DIntr();
    result = iGetTimerUsedUnusedCounters(used, unused);
    if (intr != 0) {
        EIntr();
    }
    return result;
}

/* Starts a borrowed stopwatch running. From now on it adds up time until it is stopped; if an alarm was set on it, the
   alarm now starts waiting. Form for use inside an interruption handler. In: `id`, the ticket.

   What comes out: KE_OK (0) when this call started it. 1 when it was running already. KE_ILLEGAL_ID for a bad ticket.
   KE_BUSY when its alarm is being rung right now.
   StartTimerCounter and iSetTimerAlarm call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c iStartTimerCounter
int iStartTimerCounter(int id)  {
    /* Find the stopwatch's record from the ticket. */
    Counter *c = COUNTER_OF(id);
    u_long now;
    /* Step 1. Check the ticket, and that its alarm is not being rung right now. */
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key) return KE_ILLEGAL_ID;
    if (g_Timer.current == id) return KE_BUSY;
    /* Step 2. Already running: nothing to do. */
    if (c->flags & COUNTER_RUNNING) return 1;
    /* Step 3. Note the master clock's reading as the moment it started, and mark it running. */
    now = iGetTimerSystemTime();
    c->base = now;
    c->flags |= COUNTER_RUNNING;
    /* Step 4. If it has an alarm, add it to the waiting list and reset the chip's wake-up time, in case this alarm is
       now the earliest. */
    if (c->flags & COUNTER_HANDLER) {
        InsertAlarm(c);
        SetNextComp(now);
    }
    return KE_OK;
}

/* Starts a borrowed stopwatch running (see iStartTimerCounter, which does the work). Form for ordinary code. In: `id`,
   the ticket. Out: as there.
   SetTimerAlarm calls it each time the game sets an alarm.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c StartTimerCounter
int StartTimerCounter(int id)  {
    int intr;
    int result;
    /* Hold off interruptions, start it, and allow interruptions again if they were allowed before. */
    intr = DIntr();
    result = iStartTimerCounter(id);
    if (intr != 0) {
        EIntr();
    }
    return result;
}

/* Stops a borrowed stopwatch. The time it has run is kept, so it can be read, or started again to carry on. If it had
   an alarm waiting, the alarm stops waiting too. Form for use inside an interruption handler. In: `id`, the ticket.

   What comes out: 1 when it was running and is now stopped. 0 when it was already stopped. KE_ILLEGAL_ID for a bad
   ticket. KE_BUSY when its alarm is being rung right now.
   Only StopTimerCounter calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c iStopTimerCounter
int iStopTimerCounter(int id)  {
    /* Find the stopwatch's record from the ticket. */
    Counter *c = COUNTER_OF(id);
    u_long now;
    /* Step 1. Check the ticket, and that its alarm is not being rung right now. */
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key) return KE_ILLEGAL_ID;
    if (g_Timer.current == id) return KE_BUSY;
    /* Step 2. Not running: nothing to do. */
    if (!(c->flags & COUNTER_RUNNING)) return 0;
    /* Step 3. Add the time since it was started to its total, and mark it stopped. */
    now = iGetTimerSystemTime();
    c->count += now - c->base;
    c->flags &= ~COUNTER_RUNNING;
    /* Step 4. If it has an alarm, take it out of the waiting list and reset the chip's wake-up time. */
    if (c->flags & COUNTER_HANDLER) {
        UnlinkAlarm(c);
        SetNextComp(now);
    }
    return 1;
}

/* Stops a borrowed stopwatch (see iStopTimerCounter, which does the work). Form for ordinary code. In: `id`, the
   ticket. Out: as there.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c StopTimerCounter
int StopTimerCounter(int id)  {
    int intr;
    int result;
    /* Hold off interruptions, stop it, and allow interruptions again if they were allowed before. */
    intr = DIntr();
    result = iStopTimerCounter(id);
    if (intr != 0) {
        EIntr();
    }
    return result;
}

/* Sets a borrowed stopwatch to a chosen reading, usually zero to start a new measurement. In: `id`, the ticket;
   `count`, the new reading in ticks. Out: the reading it had just before, or -1 for a bad ticket or when its alarm is
   being rung right now.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c SetTimerCount
u_long SetTimerCount(int id, u_long count)  {
    Counter *c = COUNTER_OF(id);
    int intr;
    u_long old;
    u_long now;
    /* Step 1. Hold off interruptions. */
    intr = DIntr();
    /* Step 2. Check the ticket. If it is no good, allow interruptions again and give -1. */
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key || g_Timer.current == id) {
        if (intr) EIntr();
        return -1;
    }
    /* Step 3. Work out the old reading. For a running stopwatch that is its stored total plus the time since it was
       last started; its start moment is then moved to now so the new reading counts from here. */
    old = c->count;
    if (c->flags & COUNTER_RUNNING) {
        now = iGetTimerSystemTime();
        old += now - c->base;
        c->base = now;
        c->count = count;
    } else {
        c->count = count;
    }
    /* Step 4. Allow interruptions again and give the old reading. */
    if (intr) EIntr();
    return old;
}

/* Says at what moment on the master clock a running stopwatch would have read zero: its start moment less the time it
   had already counted. Form for use inside an interruption handler. In: `id`, the ticket. Out: that moment in ticks;
   0 when the stopwatch is stopped; -1 for a bad ticket.
   Only GetTimerBaseTime calls it.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c iGetTimerBaseTime
u_long iGetTimerBaseTime(int id)  {
    /* Find the stopwatch's record from the ticket and check the ticket. */
    Counter *c = COUNTER_OF(id);
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key) return -1;
    if (c->flags & COUNTER_RUNNING) return c->base - c->count;
    return 0;
}

/* Says at what moment on the master clock a running stopwatch would have read zero (see iGetTimerBaseTime). Form for
   ordinary code. In: `id`, the ticket.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c GetTimerBaseTime
u_long GetTimerBaseTime(int id)  {
    int intr;
    u_long result;
    /* Hold off interruptions, work it out, and allow interruptions again if they were allowed before. */
    intr = DIntr();
    result = iGetTimerBaseTime(id);
    if (intr != 0) {
        EIntr();
    }
    return result;
}

/* Reads a borrowed stopwatch: how long it has run in total. Form for use inside an interruption handler. In: `id`, the
   ticket. Out: the time in ticks (147,456,000 are one second), or -1 for a bad ticket.
   Only GetTimerCount calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c iGetTimerCount
u_long iGetTimerCount(int id)  {
    /* Find the stopwatch's record from the ticket and check the ticket. */
    Counter *c = COUNTER_OF(id);
    u_long count;
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key) return -1;
    /* Start from the stored total; if it is running, add the time since it was last started. */
    count = c->count;
    if (c->flags & COUNTER_RUNNING) count += iGetTimerSystemTime() - c->base;
    return count;
}

/* Reads a borrowed stopwatch: how long it has run in total, in ticks (see iGetTimerCount). Form for ordinary code. In:
   `id`, the ticket. Out: the time, or -1 for a bad ticket.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c GetTimerCount
u_long GetTimerCount(int id)  {
    int intr;
    u_long result;
    /* Hold off interruptions, read it, and allow interruptions again if they were allowed before. */
    intr = DIntr();
    result = iGetTimerCount(id);
    if (intr != 0) {
        EIntr();
    }
    return result;
}


/* Sets an alarm on a borrowed stopwatch: when the stopwatch's reading reaches `schedule`, the service calls `handler`,
   giving it `arg`. This is how time limits are made. Form for ordinary code; iSetTimerHandler does the work. Out:
   KE_OK; KE_ILLEGAL_ID for a bad ticket; KE_BUSY when that stopwatch's alarm is ringing right now.
   SetTimerAlarm calls it each time the game sets an alarm.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c SetTimerHandler
int SetTimerHandler(int id, u_long schedule, TimerHandler handler, void *arg)  {
    int intr;
    int result;
    /* Hold off interruptions, set the alarm, and allow interruptions again if they were allowed before. */
    intr = DIntr();
    result = iSetTimerHandler(id, schedule, handler, arg);
    if (intr != 0) {
        EIntr();
    }
    return result;
}
