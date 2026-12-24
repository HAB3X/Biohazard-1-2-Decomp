// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > Dk271AF8_f2.c */
/* From Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's permission): src/Dk271AF8.cpp.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define func_00272758 classify_VIF0_status
#define func_00272A88 classify_VIF1_status
#include "sdk/common_2.h"

typedef int u128 __attribute__((mode(TI)));

#define HWREG(a) (*(volatile u32 *)(a))
#define CFC2(r, vi) asm volatile("cfc2 %0, $" #vi : "=r"(r))
#define CTC2(r, vi) asm volatile("ctc2 %0, $" #vi : : "r"(r))

s32 func_00272758(void);

s32 func_00272A88(void);

/* Switches on or off one of the first vector unit's debugging stops (the "D" stop). In: `a`, 1 for on, anything else
   for off.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00271D48
void func_00101F00(s32 a)  { u32 r; CFC2(r, vi28); if (a == 1) r |= 4; else r &= ~4; CTC2(r, vi28); }

/* Switches on or off one of the first vector unit's debugging stops (the "T" stop). In: `a`, 1 for on, anything else
   for off.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00271D78
void func_00101F30(s32 a)  { u32 r; CFC2(r, vi28); if (a == 1) r |= 8; else r &= ~8; CTC2(r, vi28); }

/* Halts VIF0, the unit that unpacks data for the first vector unit. A debugging aid. In: `mode`, 0 to halt at once, 1
   to halt after the current piece. Out: 1 when halted, 0 when it was already idle or stopped.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272680
int sceDevVif0Pause(int mode)  {
    int s = func_00272758();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003810) = 2;
    else if (mode == 1) HWREG(0x10003810) = 4;
    return 1;
}

/* Lets VIF0 (the unit that unpacks data for the first vector unit) carry on after it was halted. Out: 1 when it was
   halted and now carries on, 0 otherwise.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_002726E8
int sceDevVif0Continue(void)  {
    if (func_00272758() != 1) return 0;
    HWREG(0x10003810) = 8;
    return 1;
}

/* Pushes data into VIF0's small waiting line, 16 bytes at a time. In: the data, and how many 16-byte units. Out: how
   many were pushed.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272928
int sceDevVif0PutFifo(u128 *p, int n)  {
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
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_002729B0
int sceDevVif1Pause(int mode)  {
    int s = func_00272A88();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003C10) = 2;
    else if (mode == 1) HWREG(0x10003C10) = 4;
    return 1;
}

/* Lets VIF1 (the unit that unpacks drawing data) carry on after it was halted. Out: 1 when it was halted and now
   carries on, 0 otherwise.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272A18
int sceDevVif1Continue(void)  {
    if (func_00272A88() != 1) return 0;
    HWREG(0x10003C10) = 8;
    return 1;
}

/* Pushes data into VIF1's small waiting line, 16 bytes at a time, until it is full. In: the data, and how many 16-byte
   units. Out: how many were pushed.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272CB0
int sceDevVif1PutFifo(u128 *p, int n)  {
    int i = 0;
    while (n--) {
        if (HWREG(0x10003C00) & 0x10000000) return i;
        *(volatile u128 *)0x10005000 = *p++;
        i++;
    }
    return i;
}
