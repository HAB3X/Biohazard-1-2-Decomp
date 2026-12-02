// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libkernl/timer.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"
#include "dw4/third_party/libc/string.h"

typedef unsigned long u_long;

#define T2_COUNT (*(volatile unsigned int *)0x10001000)
#define T2_MODE (*(volatile unsigned int *)0x10001010)

#define T2_COUNT_KSEG1 0xb0001000
#define T2_MODE_KSEG1 0xb0001010
#define T2_COMP_KSEG1 0xb0001020

#define SR_EIE 0x10000
#define SR_EXL 0x2
#define SR_ERL 0x4

#define T_MODE_CLKS 0x3U
#define T_MODE_CUE 0x80U
#define T_MODE_CMPE 0x100U
#define T_MODE_OVFE 0x200U
#define T_MODE_EQUF 0x400U
#define T_MODE_OVFF 0x800U

#define INTC_TIM2 11

#define TIMER_COUNTERS 128
#define TIMER_ID_KEY_MASK 0x3ff

#define BUS_CLOCK 147456000
#define BUS_CLOCKS_100_USEC (BUS_CLOCK * 100UL / 1000000)
#define BUS_CLOCKS_200_USEC (BUS_CLOCK * 200UL / 1000000)
#define PRESCALE_L(clocks, mode) ((clocks) << (((mode) & T_MODE_CLKS) << 2))
#define PRESCALED(clocks, mode) ((clocks) >> (((mode) & T_MODE_CLKS) << 2))

#define KE_OK 0
#define KE_BUSY 0x80000010
#define KE_ERROR 0x80008001
#define KE_ILLEGAL_ID 0x80008002
#define KE_NO_COUNTER 0x80008005
#define KE_NO_HANDLER 0x80009021

#define COUNTER_RUNNING 1
#define COUNTER_HANDLER 2

typedef u_long (*TimerHandler)(int id, u_long schedule, u_long actual, void *arg, void *addr);

typedef struct Counter {
    struct Counter *next;
    struct Counter *prev;
    volatile int key;
    unsigned int flags;
    u_long base;
    u_long count;
    u_long schedule;
    TimerHandler handler;
    void *gp;
    void *arg;
    int pad[3];
} Counter;

typedef struct {
    volatile u_long overflows;
    int intcHandler;
    volatile unsigned int uniqueKey;
    volatile int usedCounters;
    Counter *freeList;
    Counter *alarms;
    volatile int current;
} TimerState;

#define COUNTER_OF(id) ((Counter *)(((unsigned int)(id) >> 10) << 6))
#define COUNTER_ID(c) (((int)(c) << 4) | (c)->key)

int AddIntcHandler2(int cause, int (*handler)(int), int next, void *arg);
void SetT2(unsigned int addr, unsigned int value);
int cbTimerHandler(int cause, void *arg, void *addr);

extern TimerState g_Timer;
extern Counter timerCounters[TIMER_COUNTERS];

// src: DW4 src/sony/libkernl/timer.c SetT2
void SetT2(unsigned int addr, unsigned int value) {
    unsigned int eie;
    unsigned int status;

    __asm__("mfc0 %0, $12" : "=r"(eie));
    eie &= SR_EIE;
    if (eie) {
        do {
            __asm__ volatile(".p2align 3\n"
                             "di\n"
                             "sync.p\n"
                             "mfc0 %0, $12" : "=r"(status));
        } while (status & SR_EIE);
    }
    __asm__ volatile("mfc0 %0, $12\n\tsync.p" : "=r"(status));
    status = ((status | SR_EXL | SR_ERL) ^ SR_EXL) | eie;
    __asm__("mtc0 %0, $12\n\tsync.p" : : "r"(status));
    *(unsigned int *)addr = value;
    __asm__(".set push\n\t.set noreorder\n\tmtc0 $31, $30\n\tsync.p\n\teret\n\t.set pop");
}

void SetT2_COUNT(unsigned int count);

void SetT2_MODE(unsigned int mode);

void SetT2_COMP(unsigned int comp);

int InitTimer(int clock);

int EndTimer(void);

int GetTimerPreScaleFactor(void);

u_long iGetTimerSystemTime(void);
void SetNextComp(u_long now);

int StartTimerSystemTime(void);

int StopTimerSystemTime(void);

void SetNextComp(u_long now);

void InsertAlarm(Counter *alarm);

Counter *UnlinkAlarm(Counter *alarm);

static inline u_long applyOverflow(void) {
    unsigned int count = T2_COUNT;
    unsigned int mode = T2_MODE;
    if (mode & T_MODE_OVFF) {
        g_Timer.overflows++;
        SetT2_MODE(mode & ~T_MODE_EQUF);
        count = T2_COUNT;
    }
    return PRESCALE_L((g_Timer.overflows << 16) | count, mode);
}

int cbTimerHandler(int cause, void *arg, void *addr);

static inline u_long readSystemTime(void) {
    u_long now;
    __asm__(
        ".set push\n.set noreorder\n"
        "lwu %0,0(%1)\n"
        "lw $8,0x10(%1)\n"
        "ld $10,%2\n"
        "andi $9,$8,0x800\n"
        "beq $9,$0,1f\n"
        "addiu $9,$0,2\n"
        "lwu %0,0(%1)\n"
        "daddiu $10,$10,1\n"
        "1:\n"
        "andi $8,$8,3\n"
        "dsll $10,$10,16\n"
        "movz $9,$0,$8\n"
        "or %0,%0,$10\n"
        "dsllv $9,$9,$8\n"
        "dsllv %0,%0,$9\n"
        ".set pop"
        : "=&r"(now)
        : "r"(0x10001000), "m"(g_Timer.overflows)
        : "$8", "$9", "$10", "memory");
    return now;
}

u_long iGetTimerSystemTime(void);

u_long GetTimerSystemTime(void);

int iAllocTimerCounter(void);

int AllocTimerCounter(void);

int iFreeTimerCounter(int id);

int FreeTimerCounter(int id);

int iGetTimerUsedUnusedCounters(int *used, int *unused);

int GetTimerUsedUnusedCounters(int *used, int *unused);

int iStartTimerCounter(int id);

int StartTimerCounter(int id);

int iStopTimerCounter(int id);

int StopTimerCounter(int id);

u_long SetTimerCount(int id, u_long count);

u_long isceTimerGetBaseTime(int id);

u_long GetTimerBaseTime(int id);

u_long iGetTimerCount(int id);

u_long GetTimerCount(int id);

int iSetTimerHandler(int id, u_long schedule, TimerHandler handler, void *arg);

int SetTimerHandler(int id, u_long schedule, TimerHandler handler, void *arg);

void sceTimerBusClock2USec(u_long clocks, unsigned int *sec, unsigned int *usec);

u_long sceTimerUSec2BusClock(unsigned int sec, unsigned int usec);

float sceTimerBusClock2Freq(u_long clocks);

u_long sceTimerFreq2BusClock(float freq);
