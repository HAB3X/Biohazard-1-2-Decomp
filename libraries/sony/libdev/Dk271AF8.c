// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > Dk271AF8.c */
/* Sony's device library (libdev): the states of the two vector units and their VIFs, and pausing, resetting and
   feeding the VIFs.
   From Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's permission):
   src/Dk271AF8.cpp.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/common_2.h"

typedef int u128 __attribute__((mode(TI)));

#define HWREG(a) (*(volatile u32 *)(a))
#define CFC2(r, vi) asm volatile("cfc2 %0, $" #vi : "=r"(r))
#define CTC2(r, vi) asm volatile("ctc2 %0, $" #vi : : "r"(r))

/* VIF0's registers, as the snapshot below stores them. */
typedef struct {
    u32 row[4]; /* 0x00 */
    u32 col[4]; /* 0x10 */
    u32 mask;   /* 0x20 */
    u32 code;   /* 0x24 */
    u32 stat;   /* 0x28 */
    u16 itop;   /* 0x2C */
    u16 itops;  /* 0x2E */
    u16 mark;   /* 0x30 */
    u16 num;    /* 0x32 */
    u8 err;     /* 0x34 */
    u8 cl;      /* 0x35: the two halves of CYCLE */
    u8 wl;      /* 0x36 */
    u8 mode;    /* 0x37 */
} Vif0Regs; /* size 0x38 */

/* The same for VIF1, which also has the double buffer's registers. */
typedef struct {
    u32 row[4]; /* 0x00 */
    u32 col[4]; /* 0x10 */
    u32 mask;   /* 0x20 */
    u32 code;   /* 0x24 */
    u32 stat;   /* 0x28 */
    u16 itop;   /* 0x2C */
    u16 itops;  /* 0x2E */
    u16 base;   /* 0x30 */
    u16 ofst;   /* 0x32 */
    u16 top;    /* 0x34 */
    u16 tops;   /* 0x36 */
    u16 mark;   /* 0x38 */
    u16 num;    /* 0x3A */
    u8 err;     /* 0x3C */
    u8 cl;      /* 0x3D: the two halves of CYCLE */
    u8 wl;      /* 0x3E */
    u8 mode;    /* 0x3F */
} Vif1Regs; /* size 0x40 */

int classify_VIF0_status(void);
int classify_VIF1_status(void);
void sceVu0MemReadQ(void *dst, unsigned int addr);

/* Switches on or off one of the first vector unit's debugging stops (the "D" stop). In: `a`, 1 for on, anything else
   for off.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00271D48
void set_or_clear_vi28_bit2(s32 a) {
    u32 r;

    CFC2(r, vi28);
    if (a == 1) r |= 4;
    else r &= ~4;
    CTC2(r, vi28);
}

/* Switches on or off one of the first vector unit's debugging stops (the "T" stop). In: `a`, 1 for on, anything else
   for off.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00271D78
void set_or_clear_vi28_bit3(s32 a) {
    u32 r;

    CFC2(r, vi28);
    if (a == 1) r |= 8;
    else r &= ~8;
    CTC2(r, vi28);
}

/* Says what the first vector unit (VU0, the maths co-processor) is doing. Out: 0 idle; 1 stopped at a "D" stop; 2
   stopped at a "T" stop; 3 stopped by force; 4 running.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00271DC8
int classify_VU0_status(void) {
    u32 r;
    CFC2(r, vi29);
    if (r & 2) return 1;
    if (r & 4) return 2;
    if (r & 8) return 3;
    if (r & 1) return 4;
    return 0;
}

/* Says whether either vector unit (the two maths co-processors) is running a program. Out: 1 when one is, 0 when both
   are idle.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272100
int sceVuCheckBusy(void) {
    u32 r;

    CFC2(r, vi29);
    if ((r & 0xF) == 1) return 1;
    if ((r & 0xF00) == 0x100) return 1;
    return 0;
}

/* Says what the second vector unit (VU1, which prepares 3D shapes for drawing) is doing. Out: 0 idle; 1 stopped at a
   "D" stop; 2 stopped at a "T" stop; 3 stopped by force; 4 running.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272300
int sceDevVu1Sync(void) {
    u32 r;
    int ret;
    CFC2(r, vi29);
    if (r & 0x200) ret = 1;
    else if (r & 0x400) ret = 2;
    else if (r & 0x800) ret = 3;
    else if (r & 0x100) ret = 4;
    else ret = 0;
    return ret;
}

/* Halts VIF0, the unit that unpacks data for the first vector unit. A debugging aid. In: `mode`, 0 to halt at once, 1
   to halt after the current piece. Out: 1 when halted, 0 when it was already idle or stopped.
   Games: Both games; File 2 also has its own copy in sceDevVif0Pause_f2.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272680
int sceDevVif0Pause(int mode) {
    int s = classify_VIF0_status();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003810) = 2;
    else if (mode == 1) HWREG(0x10003810) = 4;
    return 1;
}

/* Lets VIF0 (the unit that unpacks data for the first vector unit) carry on after it was halted. Out: 1 when it was
   halted and now carries on, 0 otherwise.
   Games: Both games; File 1 also has its own copy in sceDevVif0Continue_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_002726E8
int sceDevVif0Continue(void) {
    if (classify_VIF0_status() != 1) return 0;
    HWREG(0x10003810) = 8;
    return 1;
}

/* Says what VIF0 (the unit that unpacks data for the first vector unit) is doing. Out: 0 idle; 1 stopped; 2 waiting
   for another unit; 3 stopped on a fault; 4 at work.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272758
int classify_VIF0_status(void) {
    u32 s = HWREG(0x10003800);
    if (!(s & 3)) return 0;
    if (s & 0x700) return 1;
    if (s & 0xC) return 2;
    if (s & 0x3000) return 3;
    return 4;
}

/* Copies all of VIF0's settings into a record, for a debugger to show. It only works while VIF0 is idle or stopped.
   In: `regs`, the record. Out: 1 when copied, 0 when VIF0 is busy.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_002727A8
int snapshot_VIF0_registers(Vif0Regs *regs) {
    u32 cycle = HWREG(0x10003840);
    if ((u32)classify_VIF0_status() >= 2) return 0;
    regs->row[0] = HWREG(0x10003900);
    regs->row[1] = HWREG(0x10003910);
    regs->row[2] = HWREG(0x10003920);
    regs->row[3] = HWREG(0x10003930);
    regs->col[0] = HWREG(0x10003940);
    regs->col[1] = HWREG(0x10003950);
    regs->col[2] = HWREG(0x10003960);
    regs->col[3] = HWREG(0x10003970);
    regs->mask = HWREG(0x10003870);
    regs->code = HWREG(0x10003880);
    regs->stat = HWREG(0x10003800);
    regs->itop = HWREG(0x100038D0);
    regs->itops = HWREG(0x10003890);
    regs->mark = HWREG(0x10003830);
    regs->num = HWREG(0x10003860);
    regs->err = HWREG(0x10003820);
    regs->cl = cycle;
    regs->wl = cycle >> 8;
    regs->mode = HWREG(0x10003850);
    return 1;
}

/* Pushes data into VIF0's small waiting line, 16 bytes at a time. In: the data, and how many 16-byte units. Out: how
   many were pushed.
   Games: Both games; File 1 also has its own copy in sceDevVif0PutFifo_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272928
int sceDevVif0PutFifo(u128 *p, int n) {
    int i = 0;
    while (n--) {
        /* @bug: this is VIF1's "FIFO full" bit; VIF0's count field ends at bit 27, so the loop never stops early. */
        if (HWREG(0x10003800) & 0x10000000) return i;
        *(volatile u128 *)0x10004000 = *p++;
        i++;
    }
    return i;
}

/* Halts VIF1, the unit that unpacks drawing data on its way to the graphics chip. A debugging aid. In: `mode`, 0 to
   halt at once, 1 to halt after the current piece. Out: 1 when halted, 0 when it was already idle or stopped.
   Games: Both games; File 1 also has its own copy in sceDevVif1Pause_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_002729B0
int sceDevVif1Pause(int mode) {
    int s = classify_VIF1_status();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003C10) = 2;
    else if (mode == 1) HWREG(0x10003C10) = 4;
    return 1;
}

/* Lets VIF1 (the unit that unpacks drawing data) carry on after it was halted. Out: 1 when it was halted and now
   carries on, 0 otherwise.
   Games: Both games; File 1 also has its own copy in sceDevVif1Continue_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272A18
int sceDevVif1Continue(void) {
    if (classify_VIF1_status() != 1) return 0;
    HWREG(0x10003C10) = 8;
    return 1;
}

/* Says what VIF1 (the unit that unpacks drawing data on its way to the graphics chip) is doing. Out: 0 idle; 1
   stopped; 2 waiting for another unit; 3 stopped on a fault; 4 at work.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272A88
int classify_VIF1_status(void) {
    u32 s = HWREG(0x10003C00);
    if (!(s & 3)) return 0;
    if (s & 0x700) return 1;
    if (s & 0xC) return 2;
    if (s & 0x3000) return 3;
    return 4;
}

/* Copies all of VIF1's settings into a record, for a debugger to show. It only works while VIF1 is idle or stopped.
   In: `regs`, the record. Out: 1 when copied, 0 when VIF1 is busy.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272AD8
int sceDevVif1GetCnd(Vif1Regs *regs) {
    u32 cycle = HWREG(0x10003C40);
    if ((u32)classify_VIF1_status() >= 2) return 0;
    regs->row[0] = HWREG(0x10003D00);
    regs->row[1] = HWREG(0x10003D10);
    regs->row[2] = HWREG(0x10003D20);
    regs->row[3] = HWREG(0x10003D30);
    regs->col[0] = HWREG(0x10003D40);
    regs->col[1] = HWREG(0x10003D50);
    regs->col[2] = HWREG(0x10003D60);
    regs->col[3] = HWREG(0x10003D70);
    regs->mask = HWREG(0x10003C70);
    regs->code = HWREG(0x10003C80);
    regs->stat = HWREG(0x10003C00);
    regs->itop = HWREG(0x10003CD0);
    regs->itops = HWREG(0x10003C90);
    regs->base = HWREG(0x10003CA0);
    regs->ofst = HWREG(0x10003CB0);
    regs->top = HWREG(0x10003CE0);
    regs->tops = HWREG(0x10003CC0);
    regs->mark = HWREG(0x10003C30);
    regs->num = HWREG(0x10003C60);
    regs->err = HWREG(0x10003C20);
    regs->cl = cycle;
    regs->wl = cycle >> 8;
    regs->mode = HWREG(0x10003C50);
    return 1;
}

/* Pushes data into VIF1's small waiting line, 16 bytes at a time, until it is full. In: the data, and how many 16-byte
   units. Out: how many were pushed.
   Games: Both games; File 1 also has its own copy in sceDevVif1PutFifo_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272CB0
int sceDevVif1PutFifo(u128 *p, int n) {
    int i = 0;
    while (n--) {
        if (HWREG(0x10003C00) & 0x10000000) return i;
        *(volatile u128 *)0x10005000 = *p++;
        i++;
    }
    return i;
}

/* Reads where in its program the second vector unit stopped, so it can be started again from there. Out: the place.
   Games: Both games.
   Versions: Japanese. */
unsigned short read_VU_resume_address(void) {
    unsigned short q[8];

    sceVu0MemReadQ(q, 0x43A);
    return q[0];
}

/* Resets VIF0 (the unit that unpacks data for the first vector unit) and sets it to carry on past two of its three
   kinds of fault.
   Games: Both games.
   Versions: Japanese. */
void sceDevVif0Reset(void) {
    HWREG(0x10003810) = 1;
    HWREG(0x10003820) = 6;
}

/* Resets VIF1 (the unit that unpacks drawing data) and sets it to carry on past two of its three kinds of fault.
   Games: Both games.
   Versions: Japanese. */
void sceDevVif1Reset(void) {
    HWREG(0x10003C10) = 1;
    HWREG(0x10003C20) = 6;
}
