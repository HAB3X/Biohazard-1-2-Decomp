/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, browser and portal pages). */
#include "mh1/types.h"
#include "netwk_browser.h"
typedef long long s64;
typedef unsigned long long u64;
extern s8 D_003065BB[];

int b_camera_reset__Fv();
int func_001B39B0();
int func_00712920();
int func_00571270();
int func_00571790();
int func_00571A60();
int func_00571FD0();
int func_005723F0();
int func_005727B0();
int func_00572C30();
int func_005732C0();
int func_00573BC0();
int func_005765A0();

void func_00561350(void) {
    b_camera_reset__Fv();
    func_00712920();
    D_003065BB[0] = 0;
    func_001B39B0(7);
}

s32 func_0056ED60(void *);
void To_QuitMain_Init(s32);
extern u8 *D_0023C090;

void func_00574EA0(void);
void func_0056EC80(void);
void func_00561430(void);
void func_00576720(void);
extern u8 D_0023C0C8;
extern void (*D_005E1920[])(void);
extern s32 D_0023C05C;

s32 func_005615F0(void) {
    func_00574EA0();
    func_0056EC80();
    func_00561430();
    D_005E1920[D_0023C0C8]();
    func_00576720();
    return D_0023C05C;
}

void func_005631A0(void) {
    if (func_0056ED60(D_0023C08C->unk4F97C) != 0) {
        To_QuitMain_Init(0);
        D_0023C090[1] = 2;
        D_0023C090[2] = 0;
    }
}

void func_00565C00(void) {
    func_005765A0(3);
    func_005765A0(4);
    func_005765A0(3);
    func_00571270(1);
    func_00571790(1);
    func_00571A60(1);
    func_00571FD0(1);
    func_005723F0(1);
    func_005727B0(1);
    func_00572C30(1);
    func_005732C0(1);
    func_00573BC0(1);
}

extern void (*D_005E19E0[])(void);
void BsSetRenderState(s32, u32);

void func_00565C80(void) {
    D_005E19E0[D_0023C090[2]]();
    BsSetRenderState(0x14, 0xFF000000);
}
