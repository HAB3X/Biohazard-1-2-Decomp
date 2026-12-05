/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, network wrapper). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

extern s8 D_0023C0CC;
int func_0058D720();
int func_0058D730();
int Net_demo_camera_set();
extern u8 D_0068C601[];
extern s32 D_0068C61C[];
int func_001AE560();
int func_001B39B0();
int clr_item_work();
extern s8 D_0068C61A[];
extern s8 D_0068C61B[];
extern s8 D_0068C624[];
extern s8 D_0068C625[];
extern s8 D_0068C626[];
extern s8 D_0068C627[];
extern s8 D_0068C628[];
extern s8 D_0068C629[];
extern s8 D_0068C62A[];
extern s8 D_0068C62B[];
extern s8 D_0068C62C[];
extern s8 D_0068C62D[];
int flCompact();
int func_001D0300();
extern s32 D_0023C0EC;
extern s32 D_0023C0E8;
int func_0034AA60();
int func_00349E20();

s32 func_005898A0(void) {
    if (!(D_0068C601[0] & 1)) {
        return 2;
    }
    func_0058D720(0);
    func_0058D730();
    Net_demo_camera_set();
    D_0068C61C[0] = 0;
    D_0023C0CC = 0;
    return 1;
}

s32 net_ready_flag_get(void) {
    return (D_0068C601[0] & 1) == 0 ? 2 : 1;
}

void ui_gfx_page_setup(void) {
    func_001AE560();
    func_001B39B0(6);
    clr_item_work();
}

void element_config_show_A(s8 arg0, s8 arg1) {
    D_0068C624[0] = arg1;
    D_0068C625[0] = arg0;
    D_0068C61A[0] = 0;
    D_0068C61B[0] = 0;
    D_0068C61C[0] |= 0x80;
    D_0068C61C[0] |= 0x100;
    D_0068C61C[0] |= 0x200;
}

void element_config_show_B(s8 arg0, s8 arg1) {
    D_0068C626[0] = arg1;
    D_0068C627[0] = arg0;
    D_0068C61A[0] = 0;
    D_0068C61B[0] = 0;
    D_0068C61C[0] |= 0x80000;
    D_0068C61C[0] |= 0x100000;
    D_0068C61C[0] |= 0x200000;
}

void text_field_reset_show_multi(void) {
    D_0068C628[0] = 0;
    D_0068C629[0] = 0;
    D_0068C62A[0] = 0;
    D_0068C62B[0] = 0;
    D_0068C62C[0] = 0;
    D_0068C62D[0] = 0;
    D_0068C61C[0] |= 0x4000;
    D_0068C61C[0] |= 0x8000;
    D_0068C61C[0] |= 0x02000000;
}

void clr_set_work(void) {
    func_001D0300(0x4000, 8);
    func_001D0300(0x4100, 1);
    flCompact();
}

void func_00599E40(void) {
    if (D_0023C0EC == 0) {
        func_0034AA60();
        D_0023C0EC = 1;
        D_0023C0E8 = 1;
    }
}

void func_00599EB0(void) {
    if (D_0023C0EC != 0) {
        func_00349E20();
        D_0023C0EC = 0;
        D_0023C0E8 = 0;
    }
}

void func_00599EE0(void) {
    if (D_0023C0EC == 0) {
        D_0023C0E8 = 0;
        return;
    }
    func_00349E20();
}
