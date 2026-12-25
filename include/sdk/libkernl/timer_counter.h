/* Declarations for Sony's PlayStation 2 libraries: the stopwatch service's records (libkernl's timer.c), shared by
   timer.c and libkernl_00310048.c.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SDK_LIBKERNL_TIMER_COUNTER_H
#define SDK_LIBKERNL_TIMER_COUNTER_H

typedef unsigned long u_long; /* 64 bits with this compiler */

#define TIMER_COUNTERS 128        /* stopwatches the service can hand out at once */
#define TIMER_ID_KEY_MASK 0x3ff   /* a ticket's low 10 bits: the stopwatch's key, to catch an old ticket */
#define BUS_CLOCK 147456000       /* the console's clock ticks in one second */
/* Sony's answers. */
#define KE_OK 0
#define KE_BUSY 0x80000010        /* that stopwatch's alarm is running right now */
#define KE_ERROR 0x80008001
#define KE_ILLEGAL_ID 0x80008002  /* the ticket is not a current one */
#define KE_NO_COUNTER 0x80008005  /* every stopwatch is in use */
#define KE_NO_HANDLER 0x80009021
/* A stopwatch's flags. */
#define COUNTER_RUNNING 1 /* it is counting */
#define COUNTER_HANDLER 2 /* it has an alarm set */

/* An alarm function: called with the stopwatch's ticket, the time it was set for, the time now and its value. It
   answers the next time to ring, or 0 for no more. */
typedef u_long (*TimerHandler)(int id, u_long schedule, u_long actual, void *arg, void *addr);

/* One stopwatch (64 bytes). */
typedef struct Counter {
    struct Counter *next;  /* the next one in the free list or the alarm list */
    struct Counter *prev;
    volatile int key;      /* changes each time the stopwatch is handed out; the ticket's low 10 bits */
    unsigned int flags;    /* COUNTER_RUNNING, COUNTER_HANDLER */
    u_long base;
    u_long count;
    u_long schedule;       /* the reading, in ticks, at which the alarm rings */
    TimerHandler handler;
    void *gp;              /* the caller's gp register (the base for its small data), set again for the alarm */
    void *arg;
    int pad[3];
} Counter;

/* The service as a whole (g_Timer). */
typedef struct {
    volatile u_long overflows;
    int intcHandler;
    volatile unsigned int uniqueKey;
    volatile int usedCounters;
    Counter *freeList;
    Counter *alarms;
    volatile int current; /* the ticket whose alarm is running now (the timer interruption sets it) */
} TimerState;

/* A ticket holds its stopwatch's address divided by 64 (the record size), moved up 10 bits, and the key in the low 10
   bits: shifting right 10 and left 6 gives the address back. */
#define COUNTER_OF(id) ((Counter *)(((unsigned int)(id) >> 10) << 6))
#define COUNTER_ID(c) (((int)(c) << 4) | (c)->key)

extern TimerState g_Timer;

void InsertAlarm(Counter *alarm);
Counter *UnlinkAlarm(Counter *alarm);
void SetNextComp(u_long now);
u_long iGetTimerSystemTime(void);
int iSetTimerHandler(int id, u_long schedule, TimerHandler handler, void *arg);

#endif
