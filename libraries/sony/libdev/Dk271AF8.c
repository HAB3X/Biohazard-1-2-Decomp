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

/* Lets VU0's program stop at its "D" marks, or stops it doing so. VU0 is the first of the console's two small maths
   processors (vector units), beside the main processor. A vector unit's program can carry stop marks on its steps: a
   "D" (debug) mark and a "T" (trace) mark. With this switch on, VU0 stops when it reaches a D mark, so a developer can
   look at it. In: 1 for on, anything else for off. A debugging aid from Sony's library: no code in the game calls it.
   Name: worked out from what it does: Sony's sceDevVu1PutDBit sets the same switch for VU1; this one sets VU0's.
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

/* Lets VU0's program stop at its "T" marks, or stops it doing so. VU0 is the first of the console's two small maths
   processors (vector units), beside the main processor. A vector unit's program can carry stop marks on its steps: a
   "D" (debug) mark and a "T" (trace) mark. With this switch on, VU0 stops when it reaches a T mark, so a developer can
   look at it. In: 1 for on, anything else for off. A debugging aid from Sony's library: no code in the game calls it.
   Name: worked out from what it does: Sony's sceDevVu1PutTBit sets the same switch for VU1; this one sets VU0's.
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

/* Says what VU0 is doing, from its status setting. VU0 is the first of the console's two small maths processors (vector
   units), beside the main processor. sceDevVu0Pause and resume_VU0_on_status_1_to_3 ask it; no code in the game calls
   those. Out: 0 idle; 1 stopped at a "D" mark; 2 stopped at a "T" mark; 3 stopped by force; 4 running.
   Name: worked out from what it does (first given by a fan's label list). The code reads VU0's status and gives one
   number for each state.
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

/* Says whether either vector unit (VU0 or VU1, the console's two small maths processors) is running a program, not held
   at a stop. sceDevVu1GetCnd and sceDevVu1PutCnd ask it first; no code in the game calls those. Out: 1 when one is, 0
   when neither is.
   Name: Sony's, from Pro Evolution Soccer 6's decomp.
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

/* Says what VU1 is doing; it only reports and does not wait. VU1 is the second of the console's two small maths
   processors (vector units); it works out what is drawn. sceDevVu1Pause and resume_VU1_on_status_1_to_3 ask it; no code
   in the game calls those. Out: 0 idle; 1 stopped at a "D" (debug) mark; 2 stopped at a "T" (trace) mark; 3 stopped by
   force; 4 running.
   Name: Sony's, from Shadow of Rome's symbol list.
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

/* Halts VIF0. VIF0 is the unit in front of VU0 that unpacks the data sent to it. In: 0 to halt at once, 1 to halt when
   it finishes the block of data it is on. Out: 1 when asked to halt, 0 when it was idle or stopped already. A debugging
   aid from Sony's library: no code in the game calls it.
   Name: Sony's, from King's Field IV's decomp (other decomps have the same code under the same name).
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

/* Lets VIF0 carry on after sceDevVif0Pause halted it. VIF0 is the unit in front of VU0 that unpacks the data sent to
   it. Out: 1 when it was halted and now carries on, 0 otherwise. A debugging aid from Sony's library: no code in the
   game calls it.
   Name: Sony's, from King's Field IV's decomp (other decomps have the same code under the same name).
   Games: Both games; File 1 also has its own copy in sceDevVif0Continue_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_002726E8
int sceDevVif0Continue(void) {
    if (classify_VIF0_status() != 1) return 0;
    LIBDEV_REG32(VIF0_FBRST) = VIF_FBRST_CARRY_ON;
    return 1;
}

/* Says what VIF0 is doing, from its status setting. VIF0 is the unit in front of VU0 that unpacks the data sent to it.
   sceDevVif0Pause, sceDevVif0Continue and snapshot_VIF0_registers ask it. Out: 0 idle; 1 stopped; 2 waiting for VU0; 3
   stopped on a problem in its data; 4 at work.
   Name: worked out from what it does (first given by a fan's label list). The code reads VIF0's status and gives one
   number for each state.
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

/* Copies all of VIF0's settings into a record, so a developer's tool can show them. VIF0 is the unit in front of VU0
   that unpacks the data sent to it. A setting (register) is one value the unit keeps, read at a fixed address. Only
   while VIF0 is idle or stopped. A debugging aid from Sony's library: no code in the game calls it. In: the record.
   Out: 1 when copied, 0 when VIF0 is busy.
   Name: worked out from what it does (first given by a fan's label list). It copies VIF0's settings, as
   sceDevVif1GetCnd does VIF1's.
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

/* Pushes data into VIF0's line of waiting data, 16 bytes at a time. VIF0 is the unit in front of VU0 that unpacks the
   data sent to it. In: the data, and how many 16-byte pieces. Out: how many it pushed. A mistake in Sony's code (the
   @bug note inside) makes that always all of them. A debugging aid from Sony's library: no code in the game calls it.
   Name: Sony's, from King's Field IV's decomp (other decomps have the same code under the same name).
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

/* Halts VIF1. VIF1 is the unit in front of VU1 that unpacks drawing data on its way there. In: 0 to halt at once, 1 to
   halt when it finishes the block of data it is on. Out: 1 when asked to halt, 0 when it was idle or stopped already. A
   debugging aid from Sony's library: no code in the game calls it.
   Name: Sony's, from King's Field IV's decomp (other decomps have the same code under the same name).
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

/* Lets VIF1 carry on after sceDevVif1Pause halted it. VIF1 is the unit in front of VU1 that unpacks drawing data on its
   way there. Out: 1 when it was halted and now carries on, 0 otherwise. A debugging aid from Sony's library: no code in
   the game calls it.
   Name: Sony's, from King's Field IV's decomp (other decomps have the same code under the same name).
   Games: Both games; File 1 also has its own copy in sceDevVif1Continue_f1.c.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272A18
int sceDevVif1Continue(void) {
    if (classify_VIF1_status() != 1) return 0;
    LIBDEV_REG32(VIF1_FBRST) = VIF_FBRST_CARRY_ON;
    return 1;
}

/* Says what VIF1 is doing, from its status setting. VIF1 is the unit in front of VU1 that unpacks drawing data on its
   way there. sceDevVif1Pause, sceDevVif1Continue and sceDevVif1GetCnd ask it. Out: 0 idle; 1 stopped; 2 waiting for VU1
   or the graphics chip; 3 stopped on a problem in its data; 4 at work.
   Name: worked out from what it does (first given by a fan's label list). The code reads VIF1's status and gives one
   number for each state.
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

/* Copies all of VIF1's settings into a record ("Cnd": its condition), so a developer's tool can show them. VIF1 is the
   unit in front of VU1 that unpacks drawing data on its way there. A setting (register) is one value the unit keeps,
   read at a fixed address. Only while VIF1 is idle or stopped. A debugging aid from Sony's library: no code in the game
   calls it. In: the record. Out: 1 when copied, 0 when VIF1 is busy.
   Name: Sony's, from Shadow of Rome's symbol list.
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

/* Pushes data into VIF1's line of waiting data, 16 bytes at a time, until the line is full. VIF1 is the unit in front
   of VU1 that unpacks drawing data on its way there. In: the data, and how many 16-byte pieces. Out: how many it
   pushed. A debugging aid from Sony's library: no code in the game calls it.
   Name: Sony's, from King's Field IV's decomp (other decomps have the same code under the same name).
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

/* Reads where in its program VU1 stopped, so it can start again from there. VU1 is the second of the console's two
   small maths processors (vector units); it works out what is drawn. VU1's settings can be read through VU0's memory:
   this one is at place 0x43A (1,082), counted in 16-byte pieces. resume_VU1_on_status_1_to_3 asks it; no code in the
   game calls that. Out: the place in VU1's program.
   Name: worked out from what it does (first given by a fan's label list). It reads the place VU1 would carry on from.
   Games: Both games.
   Versions: Japanese. */
unsigned short read_VU_resume_address(void) {
    unsigned short q[8];

    sceVu0MemReadQ(q, 0x43A);
    return q[0];
}

/* Resets VIF0 and sets it to skip two kinds of problem in its data instead of stopping: a data-transfer label in the
   wrong place, and an unknown command. VIF0 is the unit in front of VU0 that unpacks the data sent to it. The game's
   start-up (init_boot_graphics_and_image) calls it once.
   Name: Sony's, from the symbol list's part for Sony's libdev.
   Games: Both games.
   Versions: Japanese. */
void sceDevVif0Reset(void) {
    LIBDEV_REG32(VIF0_FBRST) = VIF_FBRST_RESET;
    LIBDEV_REG32(VIF0_ERR) = VIF_ERR_SKIP_TAG_MISMATCH | VIF_ERR_SKIP_BAD_CODE;
}

/* Resets VIF1 and sets it to skip two kinds of problem in its data instead of stopping: a data-transfer label in the
   wrong place, and an unknown command. VIF1 is the unit in front of VU1 that unpacks drawing data on its way there. The
   game's start-up (init_boot_graphics_and_image) calls it once.
   Name: Sony's, from the symbol list's part for Sony's libdev.
   Games: Both games.
   Versions: Japanese. */
void sceDevVif1Reset(void) {
    LIBDEV_REG32(VIF1_FBRST) = VIF_FBRST_RESET;
    LIBDEV_REG32(VIF1_ERR) = VIF_ERR_SKIP_TAG_MISMATCH | VIF_ERR_SKIP_BAD_CODE;
}
