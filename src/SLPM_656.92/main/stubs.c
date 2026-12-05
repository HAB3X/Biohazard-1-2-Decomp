/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */
#include "common.h"

extern s32 D_0021EC20[];
extern s32 D_0021EC40[];
extern s32 D_0021ED60[];
extern s32 D_0021ED80[];
extern s32 D_0021EDA0[];
extern s32 D_0021EDC0[];
extern s32 D_0021EDE0[];
extern s32 D_0021EE40[];
extern s32 D_0021EE60[];
extern s32 D_0021EE80[];
extern s32 D_0021EEA0[];
extern s32 D_0021EEC0[];
extern s32 D_0021EEE0[];
extern s32 D_0021EF00[];
extern s32 D_0021EF20[];
extern s32 D_0021EF40[];
extern s32 D_0021EF60[];
extern s32 D_0021EFA0[];
extern s32 D_0021EFC0[];
extern s32 D_0021EFE0[];
extern s32 D_0021F000[];
extern s32 D_0021F060[];
extern s32 D_0023BA2C;
extern s32 D_0024AE38;
extern s32 D_00281E08[];
extern s32 f2_D_0021EE00[];
extern s32 f2_D_0021EE20[];
extern s32 f2_D_0021EF80[];
extern u8 D_0030659D[];
extern u8 D_003065CD[];
extern u8 D_00307FD0[];
extern u8 D_003137AB[];
s32 f2_func_001AD420();
s32 func_001A7280();
s32 func_001AD1B0();
s32 func_001BC2A0();
void func_001DD9A0();

void func_001A0980(s32 x);
void func_001A0990(s32 x);
s32 func_001A8A90(void);
s32 func_001AC0A0(void);
void func_001AC0B0(void);
void func_001AC0C0(void);
void func_001AC0D0(void);
void func_001AC0E0(void);
void func_001AC0F0(void);
s32 func_001AC140(s32 arg0);
s32 func_001AC9C0(void);
void func_001AEDF0(void);
void func_001AF180(void);
u8 func_001B0420(void);
void func_001B3450(void);
void func_001B3800(void);
void func_001B3810(void);
s32 func_001B3820(void);
void func_001B7A80(void);
s32 func_001B98E0(s32 arg0, s32 arg1, s32 arg2);
void func_001BA950(void);
u8 func_001BBD90(void);
void func_001BC1A0(void);
s32 func_001BC6C0(s32 arg0);
void func_001BFBE0(void);
s32 func_001C1BC0(void);
s32 func_001C1BE0(void);
s32 func_001C1C00(void);
s32 func_001C1C20(void);
s32 func_001C1C40(void);
s32 func_001C1C60(void);
s32 func_001C1C80(void);
s32 func_001C1CA0(void);
s32 func_001C1CC0(void);
s32 func_001C1CE0(void);
s32 func_001C1D00(void);
s32 func_001C1D20(void);
s32 func_001C1D40(void);
s32 func_001C1D60(void);
s32 func_001C1D80(void);
s32 func_001C1DA0(void);
s32 func_001C1DC0(void);
s32 func_001C1DE0(void);
s32 func_001C1E00(void);
s32 func_001C1E20(void);
s32 func_001C1E40(void);
s32 func_001C1E60(void);
s32 func_001C1E80(void);
s32 func_001C1EA0(void);
s32 func_001C1F20(void);
s32 func_001C50A0(void);
void func_001CCB60(void);
void func_001CCB70(void);
void func_001CF860(void);
void func_001D0560(s32 x);
s32 func_001D0990(void);
void func_001D30E0(void);

/* likely: flSetFPS (high; follows flInitPhaseFinished as in File 1 sys.c and stores the v-blank wait) */
void func_001A0980(s32 x) {
    D_00281E08[0] = x;
}

void func_001A0990(s32 x) {
    D_0023BA2C = x;
}

s32 func_001A8A90(void) {
    return 1;
}

s32 func_001AC0A0(void) {
    return 0;
}

void func_001AC0B0(void) {
}

void func_001AC0C0(void) {
}

void func_001AC0D0(void) {
}

void func_001AC0E0(void) {
}

void func_001AC0F0(void) {
}

s32 func_001AC140(s32 arg0) {
    return func_001A7280(arg0);
}

s32 func_001AC9C0(void) {
    return func_001AD1B0();
}

void func_001AEDF0(void) {
    D_0030659D[0] = 0;
}

void func_001AF180(void) {
}

u8 func_001B0420(void) {
    return D_003137AB[0];
}

void func_001B3450(void) {
}

void func_001B3800(void) {
}

void func_001B3810(void) {
}

s32 func_001B3820(void) {
    return 0;
}

void func_001B7A80(void) {
}

s32 func_001B98E0(s32 arg0, s32 arg1, s32 arg2) {
    return f2_func_001AD420(arg0, arg1, arg2);
}

void func_001BA950(void) {
}

u8 func_001BBD90(void) {
    return D_00307FD0[0];
}

void func_001BC1A0(void) {
    func_001DD9A0();
}

s32 func_001BC6C0(s32 arg0) {
    return func_001BC2A0(arg0);
}

/* likely: mc_act_stop (medium; empty, mh1 symbols neighbour) */
void func_001BFBE0(void) {
}

s32 func_001C1BC0(void) {
    return D_0021ED60[D_003065CD[0]];
}

s32 func_001C1BE0(void) {
    return D_0021ED80[D_003065CD[0]];
}

s32 func_001C1C00(void) {
    return D_0021EDA0[D_003065CD[0]];
}

s32 func_001C1C20(void) {
    return D_0021EDC0[D_003065CD[0]];
}

s32 func_001C1C40(void) {
    return D_0021EDE0[D_003065CD[0]];
}

s32 func_001C1C60(void) {
    return f2_D_0021EE00[D_003065CD[0]];
}

s32 func_001C1C80(void) {
    return f2_D_0021EE20[D_003065CD[0]];
}

s32 func_001C1CA0(void) {
    return D_0021EE40[D_003065CD[0]];
}

s32 func_001C1CC0(void) {
    return D_0021EC20[D_003065CD[0]];
}

s32 func_001C1CE0(void) {
    return D_0021EC40[D_003065CD[0]];
}

s32 func_001C1D00(void) {
    return D_0021EE60[D_003065CD[0]];
}

s32 func_001C1D20(void) {
    return D_0021EE80[D_003065CD[0]];
}

s32 func_001C1D40(void) {
    return D_0021EEA0[D_003065CD[0]];
}

s32 func_001C1D60(void) {
    return D_0021EEC0[D_003065CD[0]];
}

s32 func_001C1D80(void) {
    return D_0021EEE0[D_003065CD[0]];
}

s32 func_001C1DA0(void) {
    return D_0021EF00[D_003065CD[0]];
}

s32 func_001C1DC0(void) {
    return D_0021EF20[D_003065CD[0]];
}

s32 func_001C1DE0(void) {
    return D_0021EF40[D_003065CD[0]];
}

s32 func_001C1E00(void) {
    return D_0021EF60[D_003065CD[0]];
}

s32 func_001C1E20(void) {
    return f2_D_0021EF80[D_003065CD[0]];
}

s32 func_001C1E40(void) {
    return D_0021EFA0[D_003065CD[0]];
}

s32 func_001C1E60(void) {
    return D_0021EFC0[D_003065CD[0]];
}

s32 func_001C1E80(void) {
    return D_0021EFE0[D_003065CD[0]];
}

s32 func_001C1EA0(void) {
    return D_0021F000[D_003065CD[0]];
}

s32 func_001C1F20(void) {
    return D_0021F060[D_003065CD[0]];
}

s32 func_001C50A0(void) {
    return 0;
}

void func_001CCB60(void) {
}

void func_001CCB70(void) {
}

/* likely: CngExitSession (medium; empty, mh1 symbols neighbour) */
void func_001CF860(void) {
}

/* likely: CpInetSetLocalIpAddr (high; stores the local address, mh1 symbols neighbour) */
void func_001D0560(s32 x) {
    D_0024AE38 = x;
}

s32 func_001D0990(void) {
    return 1;
}

void func_001D30E0(void) {
}
