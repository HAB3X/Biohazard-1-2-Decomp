// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's permission): src/Dk271AF8.cpp.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define func_00272758 func_001029A8
#define func_00272A88 func_00102CD8
#include "bokura/common.h"

typedef int u128 __attribute__((mode(TI)));
#define SYSCALL(name, n) void name(void) { asm volatile("addiu $3,$0," #n "\n\tsyscall"); }

#define HWREG(a) (*(volatile u32 *)(a))
#define CFC2(r, vi) asm volatile("cfc2 %0, $" #vi : "=r"(r))
#define CTC2(r, vi) asm volatile("ctc2 %0, $" #vi : : "r"(r))
typedef struct { u64 lo, hi; } Q16;
typedef union { u128 q; Q16 s; u64 d[2]; u32 w[4]; u16 h[8]; } QU;
Q16 func_00272170(u16 addr);

#define HWREG(a) (*(volatile u32 *)(a))
s32 func_0027BD20(void);
s32 func_0027BD78(void);
extern u128 D_002BDA60[2];
s32 func_00271DC8(void);
u32 func_00271E18(void);
void func_00271E08(u32);
u16 func_00272358(void);
void func_00272348(u32);
s32 func_00272300(void);
s32 func_00272758(void);
s32 func_00272A88(void);
#define CFC2(r, vi) asm volatile("cfc2 %0, $" #vi : "=r"(r))

#define LOCK() s32 _e = func_0027BD20()
#define UNLOCK() if (_e) func_0027BD78()
int func_00271C68(void);
typedef struct { u128 vf[32]; u32 vi16, vi17, vi18, vi20, vi21, vi22; u16 vi[16]; } VuCtx;
#define CF(r, n) asm volatile("cfc2.ni %0, $vi" #n : "=r"(r))
#define CT(r, n) asm volatile("ctc2.ni %0, $vi" #n : : "r"(r))

typedef struct { u128 vf[32]; u32 r[7]; u16 h[16]; } VuCtx1;
int func_00272100(void);
void func_00272130(u16 addr, Q16 *v);

int func_00271AF8(float *a0, float *a1, float *a2, float *a3, int a4);

void func_00271BE8(void);

s32 func_00271C68(void);

void func_00271C80(void);

int func_00271C98(void);

int func_00271CF8(void);


// src: BOKURA src/Dk271AF8.cpp func_00271D48
void func_00101F00(s32 a) { u32 r; CFC2(r, vi28); if (a == 1) r |= 4; else r &= ~4; CTC2(r, vi28); }


// src: BOKURA src/Dk271AF8.cpp func_00271D78
void func_00101F30(s32 a) { u32 r; CFC2(r, vi28); if (a == 1) r |= 8; else r &= ~8; CTC2(r, vi28); }

u32 func_00271DA8(void);

u32 func_00271DB8(void);

int func_00271DC8(void);

void func_00271E08(u32 a);

u32 func_00271E18(void);

int func_00271E28(VuCtx *c);

int func_00271F98(VuCtx *c);

s32 func_00272100(void);

void func_00272130(u16 addr, Q16 *v);

Q16 func_00272170(u16 addr);

void func_002721B8(void);

int func_002721D0(void);

int func_00272230(void);

void func_00272280(s32 a);

void func_002722B0(s32 a);

u32 func_002722E0(void);

u32 func_002722F0(void);

int func_00272300(void);

void func_00272348(u32 a);

u16 func_00272358(void);

int func_00272380(VuCtx1 *c);

int func_00272510(VuCtx1 *c);

void func_00272658(void);


// src: BOKURA src/Dk271AF8.cpp func_00272680
int sceDevVif0Pause(int mode) {
    int s = func_00272758();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003810) = 2;
    else if (mode == 1) HWREG(0x10003810) = 4;
    return 1;
}


// src: BOKURA src/Dk271AF8.cpp func_002726E8
int sceDevVif0Continue(void) {
    if (func_00272758() != 1) return 0;
    HWREG(0x10003810) = 8;
    return 1;
}

u32 func_00272728(u32 a, u32 b, u32 c);

u32 func_00272748(void);

int func_00272758(void);

int func_002727A8(u8 *r);


// src: BOKURA src/Dk271AF8.cpp func_00272928
int sceDevVif0PutFifo(u128 *p, int n) {
    int i = 0;
    while (n--) {
        if (HWREG(0x10003800) & 0x10000000) return i;
        *(volatile u128 *)0x10004000 = *p++;
        i++;
    }
    return i;
}

void func_00272988(void);


// src: BOKURA src/Dk271AF8.cpp func_002729B0
int sceDevVif1Pause(int mode) {
    int s = func_00272A88();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) HWREG(0x10003C10) = 2;
    else if (mode == 1) HWREG(0x10003C10) = 4;
    return 1;
}


// src: BOKURA src/Dk271AF8.cpp func_00272A18
int sceDevVif1Continue(void) {
    if (func_00272A88() != 1) return 0;
    HWREG(0x10003C10) = 8;
    return 1;
}

u32 func_00272A58(u32 a, u32 b, u32 c);

u32 func_00272A78(void);

int func_00272A88(void);

int func_00272AD8(u8 *r);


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

int func_00272D10(u128 *p, int n);













