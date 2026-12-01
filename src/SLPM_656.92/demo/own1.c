/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern s32 D_0024B080;
extern s32 D_0024B084;
extern s32 D_0024B08C;
extern s32 D_00565540[];
extern s32 D_005658CE[];
extern s32 D_00568480[];
extern s32 D_00568AB0[];
extern s32 D_00568AC4[];
s32 f2_func_00549AC0();
s32 flSetRenderState(s32, s32);
s32 func_0019CD60(s32, s32 *);
s32 func_001AAB10(s32 *);
s32 func_001AD420(s32);
s32 func_001AD470();
s32 func_001ADD90(s32);
s32 func_001AE290();
s32 func_001AE430(s32, s32);
s32 func_001AE8E0(s32);
s32 func_001AECB0(s32 *);
s32 func_001B39B0(s32);
s32 func_001B4300(s32);
s32 func_001B4320(s32, s32);
s32 func_001B4340(s32);
s32 func_001B4370(s32);
s32 func_001B4380(s32);
s32 func_001B6980(s32);
s32 func_001B9140(s32);
s32 func_001BA870();
s32 func_00349E20();
s32 func_005403B0(s32);
s32 func_00542F70(s32);
extern s32 func_00543C40[];
extern s32 func_005442B0[];
s32 func_00549A70();
s32 func_0054BDB0(s32 *, s32 *, s32, s32);
s32 func_0054D8C0(s32);
s32 func_0054D8F0(s32);
s32 func_0054D910(s32);
extern s32 func_00553420[];
extern s32 func_00554870[];
extern s32 func_00557110[];
extern s32 func_00557DC0[];
s32 func_1B5090(s32);
s32 func_1DAC60();
s32 func_34E0C0();
s32 measure_text_width(s32);
s32 memset(s32, s32, s32);
s32 rescache_lookup_current(s32);

void func_00544250(s32 arg0);
void func_00544650(void *arg0);
void func_00544670(void *arg0);
void func_005447C0(void *arg0);
void func_00549B70(s32 arg0, s32 arg1, s32 arg2);
void func_0054B0A0(void);
void func_0054D970(u32 arg0);
void func_0054F1C0(void *arg0);
void func_0054F1E0(void *arg0);
void func_0054F210(void *arg0);
void func_0054F230(void *arg0);
void func_0054F3D0(void);
void func_0054FAA0(void);
s32 func_005516E0(s32 arg0);
s32 func_00551810(void);
s32 func_00551830(void);
void func_005518F0(void *arg0, void *arg1, s32 arg2);
void func_00552B50(void *arg0);
void func_00552B70(void *arg0);
void func_00552B90(void *arg0);
void func_00552BB0(void *arg0);
void func_00552BD0(void *arg0);
void func_00552C60(void *arg0);
void func_00552C80(s32 arg0);
void func_0055ADA0(void *arg0);
void func_0055ADB0(void *arg0);
void func_0055ADC0(u8 *arg0);
void func_0055AF40(void *arg0);
void func_0055BAE0(void);
void func_0055C2F0(void);
void func_0055F720(void);

void func_00544250(s32 arg0) {
    func_001B39B0(6);
    func_1DAC60();
    func_001AECB0(func_005442B0);
    func_001AECB0(func_00543C40);
    func_001BA870();
    func_005403B0(arg0);
}

void func_00544650(void *arg0) {
    *(s32 *)((u8 *)arg0 + 4) = 4;
    *(s32 *)((u8 *)arg0 + 8) = 0;
    *(s32 *)((u8 *)arg0 + 0xC) = 0;
}

void func_00544670(void *arg0) {
    *(s32 *)((u8 *)arg0 + 4) = 5;
    *(s32 *)((u8 *)arg0 + 8) = 0;
    *(s32 *)((u8 *)arg0 + 0xC) = 0;
}

void func_005447C0(void *arg0) {
    *(s32 *)((u8 *)arg0 + 4) = 2;
    *(s32 *)((u8 *)arg0 + 8) = 2;
    *(s32 *)((u8 *)arg0 + 0xC) = 0;
}

void func_00549B70(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 1) {
        func_00549A70();
        return;
    }
    f2_func_00549AC0();
}

void func_0054B0A0(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_v1;

    func_0054BDB0(D_005658CE, D_00565540, 5, -1);
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4300(0x18);
    temp_v0 = measure_text_width(D_00568480[0]) * 0x18;
    var_v1 = temp_v0 >> 1;
    if (temp_v0 < 0) {
        var_v1 = (s32) (temp_v0 + 1) >> 1;
    }
    temp_v0_2 = 0x280 - var_v1;
    var_a0 = temp_v0_2 >> 1;
    if (temp_v0_2 < 0) {
        var_a0 = (s32) (temp_v0_2 + 1) >> 1;
    }
    func_001B4320(var_a0, 0x2A);
    func_1B5090(D_00568480[0]);
}

void func_0054D970(u32 arg0) {
    switch (arg0) {
    case 0:
        func_0054D8C0(2);
        return;
    case 1:
        func_0054D8C0(3);
        return;
    case 2:
        func_0054D8F0(4);
        return;
    case 3:
        func_0054D8F0(1);
        return;
    case 4:
        func_0054D8F0(8);
        return;
    case 5:
        func_0054D910(6);
        return;
    case 6:
        func_0054D910(7);
        return;
    case 7:
        func_0054D910(8);
        return;
    case 8:
        func_0054D910(9);
        return;
    case 9:
        func_0054D910(0xA);
        return;
    case 10:
        func_0054D910(0xB);
        /* fallthrough */
    default:
        return;
    }
}

void func_0054F1C0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 3;
    *(s8 *)((u8 *)arg0 + 2) = 0;
    *(s8 *)((u8 *)arg0 + 3) = 0;
    *(s16 *)((u8 *)arg0 + 8) = 0;
    *(s16 *)((u8 *)arg0 + 0xA) = 0;
    *(s32 *)((u8 *)arg0 + 0x60) = 0;
}

void func_0054F1E0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 1;
    *(s8 *)((u8 *)arg0 + 2) = 0;
    *(s8 *)((u8 *)arg0 + 3) = 0;
    *(s16 *)((u8 *)arg0 + 8) = 0;
    *(s16 *)((u8 *)arg0 + 0xA) = 0;
    *(s32 *)((u8 *)arg0 + 0x60) = 0;
    *(s32 *)((u8 *)arg0 + 0x5C) = 0;
}

void func_0054F210(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 2;
    *(s8 *)((u8 *)arg0 + 2) = 0;
    *(s8 *)((u8 *)arg0 + 3) = 0;
    *(s16 *)((u8 *)arg0 + 8) = 0;
    *(s16 *)((u8 *)arg0 + 0xA) = 0;
    *(s32 *)((u8 *)arg0 + 0x60) = 0;
}

void func_0054F230(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s8 *)((u8 *)arg0 + 2) = 0;
    *(s8 *)((u8 *)arg0 + 3) = 0;
    *(s16 *)((u8 *)arg0 + 8) = 0;
    *(s16 *)((u8 *)arg0 + 0xA) = 0;
    *(s32 *)((u8 *)arg0 + 0x60) = 0;
}

void func_0054F3D0(void) {
    s32 sp1C;

    sp1C = rescache_lookup_current(0xB);
    if (sp1C != 0) {
        func_001AE290();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        func_0019CD60(1, &sp1C);
        flSetRenderState(4, sp1C);
        func_001AE430(4, 5);
        func_001AAB10(D_00568AB0);
        func_001AAB10(D_00568AC4);
    }
}

void func_0054FAA0(void) {
    if (func_001B6980(0xE) == 0) {
        func_34E0C0();
    }
}

s32 func_005516E0(s32 arg0) {
    return *(u8 *)0x311D55 & (1 << arg0);
}

s32 func_00551810(void) {
    return *(u8 *)0x311D53 & 1;
}

s32 func_00551830(void) {
    return *(u8 *)0x311D53 & 4;
}

void func_005518F0(void *arg0, void *arg1, s32 arg2) {
    *(s32 *)((u8 *)arg0 + 0x30) = (s32) *(u8 *)((u8 *)arg1 + 0);
    *(s32 *)((u8 *)arg0 + 0x34) = (s32) *(u8 *)((u8 *)arg1 + 1);
    *(s16 *)((u8 *)arg0 + 0x38) = (s16) *(u8 *)((u8 *)arg1 + 2);
    *(s16 *)((u8 *)arg0 + 0x3A) = (s16) *(u8 *)((u8 *)arg1 + 3);
    *(s16 *)((u8 *)arg0 + 0x20) = (s16) *(s16 *)((u8 *)arg1 + 4);
    *(s16 *)((u8 *)arg0 + 0x22) = (s16) *(s16 *)((u8 *)arg1 + 6);
    *(s16 *)((u8 *)arg0 + 0x24) = (s16) *(s16 *)((u8 *)arg1 + 8);
    *(s16 *)((u8 *)arg0 + 0x26) = (s16) *(s16 *)((u8 *)arg1 + 0xA);
    *(s16 *)((u8 *)arg0 + 0x28) = (s16) *(s16 *)((u8 *)arg1 + 0xC);
    *(s16 *)((u8 *)arg0 + 0x2A) = (s16) *(s16 *)((u8 *)arg1 + 0xE);
    *(s16 *)((u8 *)arg0 + 0x2C) = (s16) *(s16 *)((u8 *)arg1 + 0x10);
    *(s16 *)((u8 *)arg0 + 0x2E) = (s16) *(s16 *)((u8 *)arg1 + 0x12);
    *(s16 *)((u8 *)arg0 + 0x3C) = (s16) *(s16 *)((u8 *)arg0 + 0x20);
    *(s16 *)((u8 *)arg0 + 0x3E) = (s16) *(s16 *)((u8 *)arg0 + 0x22);
    *(s16 *)((u8 *)arg0 + 0x40) = (s16) *(s16 *)((u8 *)arg0 + 0x24);
    *(s16 *)((u8 *)arg0 + 0x42) = (s16) *(s16 *)((u8 *)arg0 + 0x26);
    *(s32 *)((u8 *)arg0 + 0x44) = arg2;
}

void func_00552B50(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 8;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552B70(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 9;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552B90(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xA;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552BB0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xB;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552BD0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xC;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552C60(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xF;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552C80(s32 arg0) {
    func_001AECB0(func_00553420);
    func_001AECB0(func_00554870);
    func_001AECB0(func_00557110);
    func_001AECB0(func_00557DC0);
    func_001B9140(3);
    func_001BA870();
    func_00542F70(arg0);
}

void func_0055ADA0(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x22A2) = 0;
}

void func_0055ADB0(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x22A2) = 1;
}

void func_0055ADC0(u8 *arg0) {
    s32 var_a2;
    u8 *var_a1;

    var_a1 = arg0 + 0x3DA0;
    var_a2 = 0x39;
    do {
        var_a2 += 1;
        *(s16 *)((u8 *)var_a1 + 2) = 0;
        var_a1 += 0x48;
    } while (var_a2 < 0x5E);
    *(s16 *)((u8 *)arg0 + 0x4B6A) = 0;
}

void func_0055AF40(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x453A) = 0;
}

void func_0055BAE0(void) {
    s32 temp_s0;

    func_001AE8E0(0);
    temp_s0 = *(s32 *)0x31381C;
    memset(temp_s0, 0, 0xAD00);
    D_0024B080 = temp_s0;
}

void func_0055C2F0(void) {
    s32 temp_v1;

    temp_v1 = D_0024B084;
    if (temp_v1 == 2) {
        func_001AD420(0);
    } else if (temp_v1 != 0) {
        D_0024B084 = 0;
        func_001ADD90(0);
    }
    func_00349E20();
}

void func_0055F720(void) {
    D_0024B08C = 0;
    func_001AD470();
    func_001B39B0(6);
}
