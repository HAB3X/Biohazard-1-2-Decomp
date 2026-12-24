// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_00310048.c */
/* From Kingdom Hearts II's decomp (sh1ftmaker/kh2, MIT; its licence is in the LICENSE of this library's folder): src/sdk/libkernl_00310048.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

// cc: ee-gcc2.9-991111 -O2 -G0
/* From Kingdom Hearts II's decomp (sh1ftmaker/kh2, MIT; its licence is in the LICENSE of this library's folder): src/sdk/libkernl_00310048.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define func_00310670 iSetTimerHandler
#define func_003107e8 TimerBusClock2USec
#define func_00310890 TimerUSec2BusClock
#define func_00310900 TimerBusClock2Freq
#define func_00312db8 __udivdi3

extern void func_0030fc28_c(void *) asm("UnlinkAlarm");

extern void func_0030fba0_c(void *) asm("InsertAlarm");

extern unsigned long func_00312db8(unsigned long a, unsigned long b);

typedef struct Blk_w1260 { struct Blk_w1260 *next; int x4; volatile unsigned int id; int flags; } Blk_w1260;

typedef struct { int x0, x4, x8, xc; int count; Blk_w1260 *free; int x18; unsigned int cur; } Mgr_w1260;

extern Mgr_w1260 D_00367118_a asm("g_Timer");

extern struct S7118 { int a, b, c, d, e; };

extern struct S7118 D_00367118_b asm("g_Timer");

typedef struct { char pad[0x1c]; int x1c; } G_c;

extern G_c D_00367118_c asm("g_Timer");

typedef struct { int x0, x4; unsigned int id; unsigned int flags; long start; long total; } Ctr;

typedef struct { int x0, x4, x8, xc; int count; Ctr *free; int x18; volatile unsigned int cur; } Mgr;

extern Mgr D_00367118_d asm("g_Timer");

extern struct AL { int pad0[2]; int id; unsigned int flags; int pad1[4]; long long time; void (*handler)(); void *gp; void *arg; };

extern int func_0030fa10_i(int) asm("SetNextComp");

extern int func_0030ff08_i(void) asm("iGetTimerSystemTime");

extern struct KS { int pad[7]; volatile int cur; /* the timer handler running now: the timer interrupt sets it */ };

extern struct KS D_00367118_f asm("g_Timer");

/* Sets, changes or clears the alarm on one of the stopwatch service's stopwatches. Its body is the worker behind
   SetTimerHandler (see timer.c); this copy belongs to another program on the disc.
   In: `id`, the stopwatch's ticket; `time`, the reading at which to ring; `handler`, the function to call (0 clears
   the alarm); `arg`, a value handed to it.
   Out: 0. 0x80008002 for a ticket that is not current. 0x80000010 when that stopwatch's alarm is ringing right now.
   Games: Both games.
   Versions: Japanese. */
// src: KH2 src/sdk/libkernl_00310048.c func_00310670
int func_00310670(int id, long long time, void (*handler)(), void *arg)  {
    /* Find the stopwatch's record from the ticket. */
    struct AL *p = (struct AL *)(((unsigned int)id >> 10) << 6);
    /* Step 1. Check the ticket. */
    if (id < 0 || (id & 0x3ff) != p->id)
        return 0x80008002;
    /* Step 2. Refuse while its own alarm is ringing. */
    if (D_00367118_f.cur == id)
        return 0x80000010;
    /* Step 3. If it already has an alarm waiting, take that out of the waiting list. */
    if (p->flags & 2)
        func_0030fc28_c(p);
    /* Step 4. Store the new function. None: the stopwatch has no alarm now. Otherwise store the time, the caller's
       data base register and the value, and if the stopwatch is running put the alarm in the waiting list. */
    p->handler = handler;
    if (handler == 0) {
        p->flags &= ~2U;
    } else {
        p->time = time;
        p->flags |= 2;
        asm volatile("sw $gp,%0" : "=m"(p->gp) : : "memory");
        p->arg = arg;
        if (p->flags & 1)
            func_0030fba0_c(p);
    }
    /* Step 5. Reset the chip's wake-up time for whichever alarm is now first. */
    func_0030fa10_i(func_0030ff08_i());
    return 0;
}

/* Turns a time in ticks into seconds and millionths of a second (147,456,000 ticks are one second). In: `clock`, the
   ticks; `sec`, `usec`, where to put the two parts (either may be left out).
   Games: Both games.
   Versions: Japanese. */
// src: KH2 src/sdk/libkernl_00310048.c func_003107e8
void func_003107e8(unsigned long clock, int *sec, int *usec)  {
    int s = func_00312db8(clock, 147456000);
    if (sec)
        *sec = s;
    if (usec)
        *usec = func_00312db8((clock - (unsigned long)(unsigned int)s * 147456000) * 1000000, 147456000);
}

/* Turns seconds and millionths of a second into ticks (147,456,000 ticks are one second). In: `s`, seconds; `u`,
   millionths. Out: the ticks.
   Games: Both games.
   Versions: Japanese. */
// src: KH2 src/sdk/libkernl_00310048.c func_00310890
unsigned long func_00310890(unsigned int s, unsigned int u)  {
    unsigned long x = (unsigned long)s * 147456000;
    return x + func_00312db8((unsigned long)u * 147456000, 1000000);
}

extern float __floatdisf(long);

/* Turns a length of time in ticks into a rate: how many times a second something that long would happen. In: `x`, the
   ticks. Out: times a second.
   Games: Both games.
   Versions: Japanese. */
// src: KH2 src/sdk/libkernl_00310048.c func_00310900
float func_00310900(unsigned long x)  {
    float d;
    float n = 147456000.0f;
    float r;
    /* Turn the ticks into a decimal number. A count too big for the signed conversion is halved first and doubled
       after. */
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

typedef struct E { struct E *next; int a, b, c; } E;

extern E *D_01e3b300_e asm("D_01e3b300");

extern int D_01e3b300_i asm("D_01e3b300");

typedef struct Alarm { struct Alarm *next; volatile int id; void *handler; void *arg; } Alarm;

extern Alarm *D_01e3b300_a asm("D_01e3b300");

extern struct MC { struct MC *next; volatile int id; int a; int b; };

extern struct MC *D_01e3b300_m asm("D_01e3b300");

typedef struct Sem_w8025 { struct Sem_w8025 *next; volatile int id; } Sem_w8025;

extern Sem_w8025 *D_01e3b300_s asm("D_01e3b300");

extern int D_00367138_i asm("D_00367138");

extern int D_0036713c_i asm("D_0036713c");

extern char D_01e3b308_c[] asm("D_01e3b308");

extern struct E1324 { int a; int b; int gp; int pad; };

extern struct E1324 *D_00367138;

extern unsigned int D_0036713c;

extern struct E1324 D_01e3b308[];
