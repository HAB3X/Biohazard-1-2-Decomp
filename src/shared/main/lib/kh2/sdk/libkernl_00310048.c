// cc: ee-gcc2.9-991111 -O2 -G0
/* From Kingdom Hearts II's decomp (sh1ftmaker/kh2, MIT; its licence is in the LICENSE of this library's folder): src/sdk/libkernl_00310048.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_00367118 g_Timer
#define func_0030fa10 SetNextComp
#define func_0030fba0 InsertAlarm
#define func_0030fc28 UnlinkAlarm
#define func_0030ff08 iGetTimerSystemTime
#define func_00310670 iSetTimerHandler
#define func_003107e8 TimerBusClock2USec
#define func_00310890 TimerUSec2BusClock
#define func_00310900 TimerBusClock2Freq
#define func_00312db8 __udivdi3

extern int DIntr(void);
extern void EIntr(void);
extern long func_0030ff08(void);
extern void func_0030fc28_c(void *) asm("UnlinkAlarm");
extern void func_0030fba0_c(void *) asm("InsertAlarm");
extern void func_0030fa10(long);
extern int func_0030ffd8(void);
extern void func_002fde18(void *, int, int);
extern unsigned long func_00312db8(unsigned long a, unsigned long b);

int func_00310048(void);

typedef struct Blk_w1260 { struct Blk_w1260 *next; int x4; volatile unsigned int id; int flags; } Blk_w1260;
typedef struct { int x0, x4, x8, xc; int count; Blk_w1260 *free; int x18; unsigned int cur; } Mgr_w1260;
extern Mgr_w1260 D_00367118_a asm("g_Timer");
int func_00310090(unsigned int id);

int func_00310130(int a);

extern struct S7118 { int a, b, c, d, e; };
extern struct S7118 D_00367118_b asm("g_Timer");
int func_00310180(int *p, int *q);

int func_003101d0(int *a, int *b);

typedef struct { int x0, x4, x8, xc; long x10; } T_c;
typedef struct { char pad[0x1c]; int x1c; } G_c;
extern G_c D_00367118_c asm("g_Timer");
int func_00310230(int id);

int func_003102e0(int a);

typedef struct { int x0, x4; unsigned int id; unsigned int flags; long start; long total; } Ctr;
typedef struct { int x0, x4, x8, xc; int count; Ctr *free; int x18; volatile unsigned int cur; } Mgr;
extern Mgr D_00367118_d asm("g_Timer");
int func_00310330(unsigned int id);

int func_003103f8(int a);

long func_00310448(unsigned int id, long val);

typedef struct { int f0, f4, f8, fc; long f10, f18; } T_e;
long func_00310518(int id);

extern int func_00310518_i(int) asm("func_00310518");
int func_00310560(int a);

typedef struct { int p0, p4; int id; int flags; long start; long acc; } Tm;
long func_003105b0(int id);

extern int func_003105b0_i(int) asm("func_003105b0");
int func_00310620(int a);

extern struct AL { int pad0[2]; int id; unsigned int flags; int pad1[4]; long long time; void (*handler)(); void *gp; void *arg; };
extern int func_0030fa10_i(int) asm("SetNextComp");
extern int func_0030ff08_i(void) asm("iGetTimerSystemTime");
extern struct KS { int pad[7]; int cur; };
extern struct KS D_00367118_f asm("g_Timer");
// src: KH2 src/sdk/libkernl_00310048.c func_00310670
int func_00310670(int id, long long time, void (*handler)(), void *arg) {
    struct AL *p = (struct AL *)(((unsigned int)id >> 10) << 6);
    if (id < 0 || (id & 0x3ff) != p->id)
        return 0x80008002;
    if (((volatile struct KS *)&D_00367118_f)->cur == id)
        return 0x80000010;
    if (p->flags & 2)
        func_0030fc28_c(p);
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
    func_0030fa10_i(func_0030ff08_i());
    return 0;
}

extern int func_00310670_i(int, int, int, int) asm("iSetTimerHandler");
int func_00310768(int a, int b, int c, int d);

// src: KH2 src/sdk/libkernl_00310048.c func_003107e8
void func_003107e8(unsigned long clock, int *sec, int *usec) {
    int s = func_00312db8(clock, 147456000);
    if (sec)
        *sec = s;
    if (usec)
        *usec = func_00312db8((clock - (unsigned long)(unsigned int)s * 147456000) * 1000000, 147456000);
}

// src: KH2 src/sdk/libkernl_00310048.c func_00310890
unsigned long func_00310890(unsigned int s, unsigned int u) {
    unsigned long x = (unsigned long)s * 147456000;
    return x + func_00312db8((unsigned long)u * 147456000, 1000000);
}

extern float __floatdisf(long);
// src: KH2 src/sdk/libkernl_00310048.c func_00310900
float func_00310900(unsigned long x) {
    float d;
    float n = 147456000.0f;
    float r;
    if ((long)x >= 0)
        d = __floatdisf(x);
    else {
        d = __floatdisf((x & 1) | (x >> 1));
        d = d + d;
    }
    __asm__(".set noreorder\n\tnop\n\tnop\n\tdiv.s %0,%1,%2\n\t.set reorder" : "=f"(r) : "f"(n), "f"(d));
    return r;
}

extern unsigned long func_00311cc0(float);
unsigned long func_00310958(float usec);

typedef struct E { struct E *next; int a, b, c; } E;
extern E D_01e3af00[64];
extern E *D_01e3b300_e asm("D_01e3b300");
int func_00310990(void);

typedef struct Node { struct Node *next; int x4; int (*fn)(unsigned int, int, int, int); int arg; } Node;
extern int D_01e3b300_i asm("D_01e3b300");
int func_003109e0(unsigned int a, int b, int c, Node* n);

typedef struct Alarm { struct Alarm *next; volatile int id; void *handler; void *arg; } Alarm;
extern Alarm *D_01e3b300_a asm("D_01e3b300");
extern void func_00310768_v(int, long, void *, void *) asm("func_00310768");
extern void func_003102e0_v(int) asm("func_003102e0");
static inline Alarm *alloc_alarm(void) {
    Alarm *a = D_01e3b300_a;
    if (a)
        D_01e3b300_a = a->next;
    return a;
}
static inline void free_alarm(Alarm *a) {
    a->next = D_01e3b300_a;
    D_01e3b300_a = a;
}
int func_00310a40(long time, void *handler, void *arg);

extern struct MC { struct MC *next; volatile int id; int a; int b; };
extern struct MC *D_01e3b300_m asm("D_01e3b300");
extern int func_00310670_m(int, int, void *, void *) asm("iSetTimerHandler");
__inline__ struct MC *mc_alloc(void);
__inline__ void mc_free(struct MC *p);
int func_00310b70(int a0, int a1, int a2);

typedef struct Sem_w8025 { struct Sem_w8025 *next; volatile int id; } Sem_w8025;
extern Sem_w8025 *D_01e3b300_s asm("D_01e3b300");
int func_00310c60(unsigned int id);

typedef struct { int next; volatile int id; } Sem_w1055;
int func_00310d08(unsigned int id);

extern int D_00367138_i asm("D_00367138");
extern int D_0036713c_i asm("D_0036713c");
extern char D_01e3b308_c[] asm("D_01e3b308");
void func_00310d80(void);

extern struct E1324 { int a; int b; int gp; int pad; };
extern struct E1324 *D_00367138;
extern unsigned int D_0036713c;
extern struct E1324 D_01e3b308[];
struct E1324 *func_00310da8(struct E1324 *tbl, unsigned int n);

int func_00310e28(int id, int a, int b);

int func_00310ee0(int id);
