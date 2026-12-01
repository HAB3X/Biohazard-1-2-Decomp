/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern u8 D_0071A004[];
extern u8 D_0071A005[];
extern s16 D_0071A006[];
s32 func_005F4080();
s32 func_005F41F0(u8 *, u8 *);
s32 func_005F4B30(u8);
s32 func_00652B50(u8 *, s32);
void *func_006EFE00();
s32 func_007037C0(u8 *);
s32 func_00703840();
s32 func_00703A60();
s32 func_00713D80(u8 *);

void func_006EF530(void *arg0, void *arg1);
void *func_006EF560(void *arg0, void *arg1);
void func_007036D0(void *arg0);
void func_00703740(u8 *arg0);
void func_007039B0(void *arg0);
void func_00713D00(u8 *arg0);

void func_006EF530(void *arg0, void *arg1) {
    s16 temp_v1;

    D_0071A004[0] = *(u8 *)((u8 *)arg0 + 8);
    D_0071A005[0] = *(u8 *)((u8 *)arg0 + 9);
    temp_v1 = *(s16 *)((u8 *)arg0 + 0x540);
    *(s16 *)((u8 *)arg1 + 0x1C) = temp_v1;
    D_0071A006[0] = temp_v1;
}

void *func_006EF560(void *arg0, void *arg1) {
    s16 temp_v1;
    void *temp_v0;

    temp_v0 = func_006EFE00();
    if (temp_v0 == NULL) {
        return NULL;
    }
    *(u8 *)((u8 *)temp_v0 + 8) = (u8) *(u8 *)((u8 *)arg1 + 0);
    *(u8 *)((u8 *)temp_v0 + 9) = (u8) *(u8 *)((u8 *)arg1 + 1);
    *(s8 *)((u8 *)temp_v0 + 0xA) = 0;
    *(s8 *)((u8 *)temp_v0 + 0xB) = 0;
    temp_v1 = *(s16 *)((u8 *)arg1 + 2);
    *(s16 *)((u8 *)arg0 + 0x1C) = temp_v1;
    *(s16 *)((u8 *)temp_v0 + 0x540) = temp_v1;
    return temp_v0;
}

void func_007036D0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0xFEB) = 2;
    *(s8 *)((u8 *)arg0 + 1) = 1;
}

void func_00703740(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = func_005F4080();
    if (temp_v0 == 0) {
        func_007037C0(arg0);
        func_005F41F0(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        func_005F4B30(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    func_00652B50(arg0, 0);
}

void func_007039B0(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xBB8) = (s32) (*(s32 *)((u8 *)arg0 + 0xBB8) | 0x4000);
    *(u16 *)((u8 *)arg0 + 0x546) = (u16) (*(u16 *)((u8 *)arg0 + 0x546) & 0xFFFE);
    if (*(s8 *)((u8 *)arg0 + 0xFE8) == 0) {
        func_00703840();
        func_00703A60();
    }
}

void func_00713D00(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = func_005F4080();
    if (temp_v0 == 0) {
        func_00713D80(arg0);
        func_005F41F0(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        func_005F4B30(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    func_00652B50(arg0, 0);
}
