// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's permission): src/Dk271AF8.cpp.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#define func_00272758 classify_VIF0_status_by_low_state_stall_and_interrupt_masks_candidate
#define func_00272A88 classify_VIF1_status_by_low_state_stall_and_interrupt_masks_candidate
#include "bokura/common.h"

typedef int u128 __attribute__((mode(TI)));

#define HWREG(a) (*(volatile u32 *)(a))
#define CFC2(r, vi) asm volatile("cfc2 %0, $" #vi : "=r"(r))
#define CTC2(r, vi) asm volatile("ctc2 %0, $" #vi : : "r"(r))
#define HWREG(a) (*(volatile u32 *)(a))

s32 func_00272758(void);

s32 func_00272A88(void);

#define CFC2(r, vi) asm volatile("cfc2 %0, $" #vi : "=r"(r))

// src: BOKURA src/Dk271AF8.cpp func_00271D48
void func_00101F00(s32 a)  { u32 r; CFC2(r, vi28); if (a == 1) r |= 4; else r &= ~4; CTC2(r, vi28); }

// src: BOKURA src/Dk271AF8.cpp func_00271D78
void func_00101F30(s32 a)  { u32 r; CFC2(r, vi28); if (a == 1) r |= 8; else r &= ~8; CTC2(r, vi28); }

// src: BOKURA src/Dk271AF8.cpp func_00272680
int sceDevVif0Pause(int mode)  {
    int s = func_00272758();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003810) = 2;
    else if (mode == 1) HWREG(0x10003810) = 4;
    return 1;
}

// src: BOKURA src/Dk271AF8.cpp func_002726E8
int sceDevVif0Continue(void)  {
    if (func_00272758() != 1) return 0;
    HWREG(0x10003810) = 8;
    return 1;
}

int func_00272758(void);

// src: BOKURA src/Dk271AF8.cpp func_00272928
int sceDevVif0PutFifo(u128 *p, int n)  {
    int i = 0;
    while (n--) {
        if (HWREG(0x10003800) & 0x10000000) return i;
        *(volatile u128 *)0x10004000 = *p++;
        i++;
    }
    return i;
}

// src: BOKURA src/Dk271AF8.cpp func_002729B0
int sceDevVif1Pause(int mode)  {
    int s = func_00272A88();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003C10) = 2;
    else if (mode == 1) HWREG(0x10003C10) = 4;
    return 1;
}

// src: BOKURA src/Dk271AF8.cpp func_00272A18
int sceDevVif1Continue(void)  {
    if (func_00272A88() != 1) return 0;
    HWREG(0x10003C10) = 8;
    return 1;
}

int func_00272A88(void);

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
