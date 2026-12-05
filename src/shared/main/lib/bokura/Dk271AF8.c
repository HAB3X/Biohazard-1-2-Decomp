// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's permission): src/Dk271AF8.cpp.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "bokura/common.h"

typedef int u128 __attribute__((mode(TI)));

#define HWREG(a) (*(volatile u32 *)(a))
#define CFC2(r, vi) asm volatile("cfc2 %0, $" #vi : "=r"(r))
#define CTC2(r, vi) asm volatile("ctc2 %0, $" #vi : : "r"(r))
#define HWREG(a) (*(volatile u32 *)(a))

s32 func_00102018(void);

s32 func_00102550(void);

s32 func_001029A8(void);

s32 func_00102CD8(void);

#define CFC2(r, vi) asm volatile("cfc2 %0, $" #vi : "=r"(r))

int sceVuCheckBusy(void);

// src: BOKURA src/Dk271AF8.cpp func_00271D48
void func_00101F98(s32 a)  { u32 r; CFC2(r, vi28); if (a == 1) r |= 4; else r &= ~4; CTC2(r, vi28); }

// src: BOKURA src/Dk271AF8.cpp func_00271D78
void func_00101FC8(s32 a)  { u32 r; CFC2(r, vi28); if (a == 1) r |= 8; else r &= ~8; CTC2(r, vi28); }

// src: BOKURA src/Dk271AF8.cpp func_00271DC8
int func_00102018(void)  {
    u32 r;
    CFC2(r, vi29);
    if (r & 2) return 1;
    if (r & 4) return 2;
    if (r & 8) return 3;
    if (r & 1) return 4;
    return 0;
}

// src: BOKURA src/Dk271AF8.cpp func_00272100
s32 sceVuCheckBusy(void)  { u32 r; CFC2(r, vi29); if ((r & 0xF) == 1) return 1; else if ((r & 0xF00) == 0x100) return 1; return 0; }

// src: BOKURA src/Dk271AF8.cpp func_00272300
int func_00102550(void)  {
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

// src: BOKURA src/Dk271AF8.cpp func_00272680
int sceDevVif0Pause(int mode)  {
    int s = func_001029A8();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003810) = 2;
    else if (mode == 1) HWREG(0x10003810) = 4;
    return 1;
}

// src: BOKURA src/Dk271AF8.cpp func_002726E8
int sceDevVif0Continue(void)  {
    if (func_001029A8() != 1) return 0;
    HWREG(0x10003810) = 8;
    return 1;
}

// src: BOKURA src/Dk271AF8.cpp func_00272758
int func_001029A8(void)  {
    u32 s = HWREG(0x10003800);
    if (!(s & 3)) return 0;
    if (s & 0x700) return 1;
    if (s & 0xC) return 2;
    if (s & 0x3000) return 3;
    return 4;
}

// src: BOKURA src/Dk271AF8.cpp func_002727A8
int func_001029F8(u8 *r)  {
    u32 code = HWREG(0x10003840);
    if ((u32)func_001029A8() >= 2) return 0;
    *(u32 *)(r + 0x00) = HWREG(0x10003900);
    *(u32 *)(r + 0x04) = HWREG(0x10003910);
    *(u32 *)(r + 0x08) = HWREG(0x10003920);
    *(u32 *)(r + 0x0C) = HWREG(0x10003930);
    *(u32 *)(r + 0x10) = HWREG(0x10003940);
    *(u32 *)(r + 0x14) = HWREG(0x10003950);
    *(u32 *)(r + 0x18) = HWREG(0x10003960);
    *(u32 *)(r + 0x1C) = HWREG(0x10003970);
    *(u32 *)(r + 0x20) = HWREG(0x10003870);
    *(u32 *)(r + 0x24) = HWREG(0x10003880);
    *(u32 *)(r + 0x28) = HWREG(0x10003800);
    *(u16 *)(r + 0x2C) = HWREG(0x100038D0);
    *(u16 *)(r + 0x2E) = HWREG(0x10003890);
    *(u16 *)(r + 0x30) = HWREG(0x10003830);
    *(u16 *)(r + 0x32) = HWREG(0x10003860);
    r[0x34] = HWREG(0x10003820);
    r[0x35] = code;
    r[0x36] = code >> 8;
    r[0x37] = HWREG(0x10003850);
    return 1;
}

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
    int s = func_00102CD8();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003C10) = 2;
    else if (mode == 1) HWREG(0x10003C10) = 4;
    return 1;
}

// src: BOKURA src/Dk271AF8.cpp func_00272A18
int sceDevVif1Continue(void)  {
    if (func_00102CD8() != 1) return 0;
    HWREG(0x10003C10) = 8;
    return 1;
}

// src: BOKURA src/Dk271AF8.cpp func_00272A88
int func_00102CD8(void)  {
    u32 s = HWREG(0x10003C00);
    if (!(s & 3)) return 0;
    if (s & 0x700) return 1;
    if (s & 0xC) return 2;
    if (s & 0x3000) return 3;
    return 4;
}

// src: BOKURA src/Dk271AF8.cpp func_00272AD8
int func_00102D28(u8 *r)  {
    u32 code = HWREG(0x10003C40);
    if ((u32)func_00102CD8() >= 2) return 0;
    *(u32 *)(r + 0x00) = HWREG(0x10003D00);
    *(u32 *)(r + 0x04) = HWREG(0x10003D10);
    *(u32 *)(r + 0x08) = HWREG(0x10003D20);
    *(u32 *)(r + 0x0C) = HWREG(0x10003D30);
    *(u32 *)(r + 0x10) = HWREG(0x10003D40);
    *(u32 *)(r + 0x14) = HWREG(0x10003D50);
    *(u32 *)(r + 0x18) = HWREG(0x10003D60);
    *(u32 *)(r + 0x1C) = HWREG(0x10003D70);
    *(u32 *)(r + 0x20) = HWREG(0x10003C70);
    *(u32 *)(r + 0x24) = HWREG(0x10003C80);
    *(u32 *)(r + 0x28) = HWREG(0x10003C00);
    *(u16 *)(r + 0x2C) = HWREG(0x10003CD0);
    *(u16 *)(r + 0x2E) = HWREG(0x10003C90);
    *(u16 *)(r + 0x30) = HWREG(0x10003CA0);
    *(u16 *)(r + 0x32) = HWREG(0x10003CB0);
    *(u16 *)(r + 0x34) = HWREG(0x10003CE0);
    *(u16 *)(r + 0x36) = HWREG(0x10003CC0);
    *(u16 *)(r + 0x38) = HWREG(0x10003C30);
    *(u16 *)(r + 0x3A) = HWREG(0x10003C60);
    r[0x3C] = HWREG(0x10003C20);
    r[0x3D] = code;
    r[0x3E] = code >> 8;
    r[0x3F] = HWREG(0x10003C50);
    return 1;
}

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

void sceVu0MemReadQ(void *dst, unsigned int addr);

unsigned short func_001025A8(void) {
    unsigned short q[8];

    sceVu0MemReadQ(q, 0x43A);
    return q[0];
}

void sceDevVif0Reset(void) {
    *(volatile unsigned int *)0x10003810 = 1;
    *(volatile unsigned int *)0x10003820 = 6;
}


void sceDevVif1Reset(void) {
    *(volatile unsigned int *)0x10003C10 = 1;
    *(volatile unsigned int *)0x10003C20 = 6;
}
