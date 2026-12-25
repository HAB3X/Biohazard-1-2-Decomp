// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > Dk271AF8.c */
/* Sony's device library (libdev), a set of debugging aids: what the two vector units and their VIFs are doing, and
   pausing, resetting and feeding the VIFs. The game keeps them from Sony's library; nothing it shows the player
   comes from here.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one; a VIF is the
   unit in front of each that unpacks the data sent to it; a register is one of a unit's settings, read and written
   at a fixed address. include/sdk/libdev/libdev_internal.h names each address and switch.
   From Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's permission):
   src/Dk271AF8.cpp.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/common_2.h"
#include "sdk/libdev/libdev_internal.h"

/* Read and write VU0's control settings vi28 and vi29, in the plain "cfc2"/"ctc2" spelling of Bokura's code (the
   header's LIBDEV_CFC2 spells it "cfc2.ni"). */
#define CFC2(r, vi) asm volatile("cfc2 %0, $" #vi : "=r"(r))
#define CTC2(r, vi) asm volatile("ctc2 %0, $" #vi : : "r"(r))

#define VIF0_REG(reg) LIBDEV_VIF_REG32(VIF0_STAT, reg)
#define VIF1_REG(reg) LIBDEV_VIF_REG32(VIF1_STAT, reg)

int classify_VIF0_status(void);
int classify_VIF1_status(void);
void sceVu0MemReadQ(void *dst, unsigned int addr);

/* Lets VU0's program stop at its "D" marks, or stops it doing so. In: 1 for on, anything else for off.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00271D48
void sceDevVu0PutDBit(s32 on) {
    u32 r;

    CFC2(r, vi28);
    if (on == 1) r |= VU0_D_STOPS_ON;
    else r &= ~VU0_D_STOPS_ON;
    CTC2(r, vi28);
}

/* The same for VU0's "T" marks. In: 1 for on, anything else for off.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00271D78
void sceDevVu0PutTBit(s32 on) {
    u32 r;

    CFC2(r, vi28);
    if (on == 1) r |= VU0_T_STOPS_ON;
    else r &= ~VU0_T_STOPS_ON;
    CTC2(r, vi28);
}

/* Says what VU0 is doing. Out: 0 idle; 1 stopped at a "D" mark; 2 stopped at a "T" mark; 3 stopped by force;
   4 running.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00271DC8
int classify_VU0_status(void) {
    u32 r;
    CFC2(r, vi29);
    if (r & VU0_AT_D_STOP) return 1;
    if (r & VU0_AT_T_STOP) return 2;
    if (r & VU0_FORCE_STOPPED) return 3;
    if (r & VU0_BUSY) return 4;
    return 0;
}

/* Says whether either vector unit is running a program (busy, not held at a stop). Out: 1 when one is, 0 when
   neither is.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272100
int sceVuCheckBusy(void) {
    u32 r;

    CFC2(r, vi29);
    if ((r & VU_STAT_VU0_MASK) == VU0_BUSY) return 1;
    if ((r & VU_STAT_VU1_MASK) == VU1_BUSY) return 1;
    return 0;
}

/* Says what VU1 is doing; it only reports and does not wait. Out: 0 idle; 1 stopped at a "D" mark; 2 stopped at a
   "T" mark; 3 stopped by force; 4 running.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272300
int sceDevVu1Sync(void) {
    u32 r;
    int ret;
    CFC2(r, vi29);
    if (r & VU1_AT_D_STOP) ret = 1;
    else if (r & VU1_AT_T_STOP) ret = 2;
    else if (r & VU1_FORCE_STOPPED) ret = 3;
    else if (r & VU1_BUSY) ret = 4;
    else ret = 0;
    return ret;
}

/* Halts VIF0 (the unit in front of VU0). In: 0 to halt at once, 1 to halt after the piece it is on. Out: 1 when
   asked to halt, 0 when it was idle or stopped already.
   Games: Both games; File 2 also has its own copy in sceDevVif0Pause_f2.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272680
int sceDevVif0Pause(int mode) {
    int s = classify_VIF0_status();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) LIBDEV_REG32(VIF0_FBRST) = VIF_FBRST_FORCE_BREAK;
    else if (mode == 1) LIBDEV_REG32(VIF0_FBRST) = VIF_FBRST_STOP;
    return 1;
}

/* Lets VIF0 carry on after a halt. Out: 1 when it was stopped and now carries on, 0 otherwise.
   Games: Both games; File 1 also has its own copy in sceDevVif0Continue_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_002726E8
int sceDevVif0Continue(void) {
    if (classify_VIF0_status() != 1) return 0;
    LIBDEV_REG32(VIF0_FBRST) = VIF_FBRST_CARRY_ON;
    return 1;
}

/* Says what VIF0 is doing. Out: 0 idle; 1 stopped; 2 waiting for its vector unit; 3 stopped on a problem in its
   data; 4 at work.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272758
int classify_VIF0_status(void) {
    u32 s = LIBDEV_REG32(VIF0_STAT);
    if (!(s & VIF_STAT_VPS_MASK)) return 0;
    if (s & VIF_STAT_STOPPED_MASK) return 1;
    if (s & VIF_STAT_WAITING_MASK) return 2;
    if (s & VIF_STAT_ERROR_MASK) return 3;
    return 4;
}

/* Copies all of VIF0's registers into a record, for a debugging screen. Only while VIF0 is idle or stopped. In: the
   record. Out: 1 when copied, 0 when VIF0 is busy.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_002727A8
int snapshot_VIF0_registers(LibdevVif0Registers *regs) {
    u32 cycle = VIF0_REG(VIF_CYCLE);
    if ((u32)classify_VIF0_status() >= 2) return 0;
    regs->row[0] = VIF0_REG(VIF_ROW + 0x00);
    regs->row[1] = VIF0_REG(VIF_ROW + 0x10);
    regs->row[2] = VIF0_REG(VIF_ROW + 0x20);
    regs->row[3] = VIF0_REG(VIF_ROW + 0x30);
    regs->col[0] = VIF0_REG(VIF_COL + 0x00);
    regs->col[1] = VIF0_REG(VIF_COL + 0x10);
    regs->col[2] = VIF0_REG(VIF_COL + 0x20);
    regs->col[3] = VIF0_REG(VIF_COL + 0x30);
    regs->mask = VIF0_REG(VIF_MASK);
    regs->code = VIF0_REG(VIF_CODE);
    regs->stat = LIBDEV_REG32(VIF0_STAT);
    regs->itop = VIF0_REG(VIF_ITOP);
    regs->itops = VIF0_REG(VIF_ITOPS);
    regs->mark = VIF0_REG(VIF_MARK);
    regs->num = VIF0_REG(VIF_NUM);
    regs->error = LIBDEV_REG32(VIF0_ERR);
    regs->cycle_length = cycle;     /* CYCLE holds two byte-sized lengths */
    regs->write_length = cycle >> 8;
    regs->mode = VIF0_REG(VIF_MODE);
    return 1;
}

/* Pushes data into VIF0's line of waiting data, 16 bytes at a time. In: the data, and how many 16-byte pieces.
   Out: how many it pushed: always all of them (see the @bug).
   Games: Both games; File 1 also has its own copy in sceDevVif0PutFifo_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272928
int sceDevVif0PutFifo(LibdevUint128 *p, int n) {
    int i = 0;
    while (n--) {
        /* @bug: VIF1's "line full" bit. VIF0's line is shorter and never sets it, so this never stops the push. */
        if (LIBDEV_REG32(VIF0_STAT) & VIF_STAT_FIFO_FULL) return i;
        *(volatile LibdevUint128 *)VIF0_FIFO = *p++;
        i++;
    }
    return i;
}

/* Halts VIF1 (the unit in front of VU1). In: 0 to halt at once, 1 to halt after the piece it is on. Out: 1 when
   asked to halt, 0 when it was idle or stopped already.
   Games: Both games; File 1 also has its own copy in sceDevVif1Pause_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_002729B0
int sceDevVif1Pause(int mode) {
    int s = classify_VIF1_status();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) LIBDEV_REG32(VIF1_FBRST) = VIF_FBRST_FORCE_BREAK;
    else if (mode == 1) LIBDEV_REG32(VIF1_FBRST) = VIF_FBRST_STOP;
    return 1;
}

/* Lets VIF1 carry on after a halt. Out: 1 when it was stopped and now carries on, 0 otherwise.
   Games: Both games; File 1 also has its own copy in sceDevVif1Continue_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272A18
int sceDevVif1Continue(void) {
    if (classify_VIF1_status() != 1) return 0;
    LIBDEV_REG32(VIF1_FBRST) = VIF_FBRST_CARRY_ON;
    return 1;
}

/* Says what VIF1 is doing. Out: 0 idle; 1 stopped; 2 waiting for its vector unit or the graphics chip; 3 stopped on
   a problem in its data; 4 at work.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272A88
int classify_VIF1_status(void) {
    u32 s = LIBDEV_REG32(VIF1_STAT);
    if (!(s & VIF_STAT_VPS_MASK)) return 0;
    if (s & VIF_STAT_STOPPED_MASK) return 1;
    if (s & VIF_STAT_WAITING_MASK) return 2;
    if (s & VIF_STAT_ERROR_MASK) return 3;
    return 4;
}

/* Copies all of VIF1's registers into a record ("Cnd": its condition), for a debugging screen. Only while VIF1 is
   idle or stopped. In: the record. Out: 1 when copied, 0 when VIF1 is busy.
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272AD8
int sceDevVif1GetCnd(LibdevVif1Registers *regs) {
    u32 cycle = VIF1_REG(VIF_CYCLE);
    if ((u32)classify_VIF1_status() >= 2) return 0;
    regs->row[0] = VIF1_REG(VIF_ROW + 0x00);
    regs->row[1] = VIF1_REG(VIF_ROW + 0x10);
    regs->row[2] = VIF1_REG(VIF_ROW + 0x20);
    regs->row[3] = VIF1_REG(VIF_ROW + 0x30);
    regs->col[0] = VIF1_REG(VIF_COL + 0x00);
    regs->col[1] = VIF1_REG(VIF_COL + 0x10);
    regs->col[2] = VIF1_REG(VIF_COL + 0x20);
    regs->col[3] = VIF1_REG(VIF_COL + 0x30);
    regs->mask = VIF1_REG(VIF_MASK);
    regs->code = VIF1_REG(VIF_CODE);
    regs->stat = LIBDEV_REG32(VIF1_STAT);
    regs->itop = VIF1_REG(VIF_ITOP);
    regs->itops = VIF1_REG(VIF_ITOPS);
    regs->base = VIF1_REG(VIF_BASE);
    regs->offset = VIF1_REG(VIF_OFST);
    regs->top = VIF1_REG(VIF_TOP);
    regs->tops = VIF1_REG(VIF_TOPS);
    regs->mark = VIF1_REG(VIF_MARK);
    regs->num = VIF1_REG(VIF_NUM);
    regs->error = LIBDEV_REG32(VIF1_ERR);
    regs->cycle_length = cycle;     /* CYCLE holds two byte-sized lengths */
    regs->write_length = cycle >> 8;
    regs->mode = VIF1_REG(VIF_MODE);
    return 1;
}

/* Pushes data into VIF1's line of waiting data, 16 bytes at a time, until the line is full. In: the data, and how
   many 16-byte pieces. Out: how many it pushed.
   Games: Both games; File 1 also has its own copy in sceDevVif1PutFifo_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272CB0
int sceDevVif1PutFifo(LibdevUint128 *p, int n) {
    int i = 0;
    while (n--) {
        if (LIBDEV_REG32(VIF1_STAT) & VIF_STAT_FIFO_FULL) return i;
        *(volatile LibdevUint128 *)VIF1_FIFO = *p++;
        i++;
    }
    return i;
}

/* Reads where in its program VU1 stopped, so it can start again from there. VU1's settings show up in VU0's memory,
   so VU0's reader fetches it (place 0x43A). Out: the place.
   Games: Both games.
   Versions: Japanese. */
unsigned short read_VU_resume_address(void) {
    unsigned short q[8];

    sceVu0MemReadQ(q, 0x43A);
    return q[0];
}

/* Resets VIF0 and sets it to skip two kinds of problem in its data (a misplaced transfer label, an unknown command)
   instead of stopping.
   Games: Both games.
   Versions: Japanese. */
void sceDevVif0Reset(void) {
    LIBDEV_REG32(VIF0_FBRST) = VIF_FBRST_RESET;
    LIBDEV_REG32(VIF0_ERR) = VIF_ERR_SKIP_TAG_MISMATCH | VIF_ERR_SKIP_BAD_CODE;
}

/* The same for VIF1.
   Games: Both games.
   Versions: Japanese. */
void sceDevVif1Reset(void) {
    LIBDEV_REG32(VIF1_FBRST) = VIF_FBRST_RESET;
    LIBDEV_REG32(VIF1_ERR) = VIF_ERR_SKIP_TAG_MISMATCH | VIF_ERR_SKIP_BAD_CODE;
}
