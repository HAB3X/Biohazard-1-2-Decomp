/* NETWK.BIN: short functions of the network wrapper. */
#include "common.h"
#include "mh1/types.h"
#include "task.h"
extern s32 D_003063E0[];
extern s32 D_003063F8[];

extern s8 D_0068C601[];
extern s8 D_0068C749[];
extern s8 D_0068C74A[];
int func_0058E290();
extern s32 D_0023C0D4;
int Ncm_spr_kill_all();
extern s8 D_0068C61A[];
extern s8 D_0068C61B[];
extern s32 D_0068C61C[];
int McActMain();
int McActResult();
int McActCheckSet();
int func_001BF610();
extern s32 D_0023C0EC;
extern s32 D_0023C0E8;
int func_0034AA60();

void ms_net_patch_set_init(void) {
    D_0068C749[0] = 0;
    D_0068C74A[0] = 0;
    D_0068C601[0] = 1;
}

s32 func_0058D420(void) {
    return 1;
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_0058D430(void) {
    func_1B6F00(0);
}

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void func_0058D440(void) {
    func_1B6F00(1);
}

s32 input_edge_flags_read(void) {
    return D_003063E0[0] | D_003063F8[0];
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_0058D530(void) {
    func_0058D4B0(0);
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void input_bit200_check_act_v2(void) {
    func_0058D4F0(0);
}

void func_0058D630(void) {
}

void func_0058D640(void) {
    func_0058E290();
}

s8 func_0058D650(void) {
    D_0023C0D4 = func_001BAB70();
    return (s8) D_0023C0D4;
}

void Net_fade_kill(void) {
    Ncm_spr_kill_all();
}

void func_0058D720(void) {
    Net_fade_kill();
}

void func_0058D730(void) {
}

void func_0058D740(void) {
}

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void func_0058D750(void) {
    McActInit(1);
}

void func_0058D760(void) {
}

void Net_demo_camera_set(void) {
}

void empty_stub_f1a0(void) {
}

void func_0058DCD0(void) {
    D_0068C61A[0] = 0;
    D_0068C61B[0] = 0;
    D_0068C61C[0] |= 0x200;
}

void redraw_flags_set_bit2000(void) {
    D_0068C61C[0] |= 0x2000;
}

void func_0058DE60(void) {
    D_0068C61C[0] |= 0x04000000;
}

void func_0058DE80(void) {
    D_0068C61C[0] |= 0x10000;
}

void func_0058DEA0(void) {
    D_0068C61C[0] |= 0x20;
}

s32 func_0058E1D0(void) {
    return 0;
}

s32 func_0058E1E0(void) {
    return 1;
}

void func_0058E1F0(void) {
}

void func_0058E200(void) {
}

s32 func_00591C00(void) {
    return 1;
}

void func_00591C10(void) {
}

void func_00591C20(void) {
}

s32 func_00593730(void) {
    return 1;
}

s32 func_00596D80(void) {
    return 1;
}

s32 func_00598800(void) {
    return 1;
}

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void func_00598A70(void) {
    McActInit(1);
}

void func_00598A90(void) {
    McActMain();
    McActResult();
}

/* The same code as func_001B9060, other symbols. */
void func_00598AC0(s32 n) {
    func_1BE830(0, n);
}

void func_00598B20(void) {
    McActCheckSet();
}

void func_00598B70(void) {
    func_001BF610();
}

void func_005996A0(Task *t);

/* The same code as func_00540080, other symbols. */
void func_00599570(Task *t) {
    switch (t->step) {
    case 0:
        func_005995C0(t);
        break;
    case 1:
        func_005996A0(t);
        break;
    }
}

void Obj_FreeAll(Task *t);

/* The same code as func_00540080, other symbols. */
void func_00599730(Task *t) {
    switch (t->step) {
    case 0:
        func_00599780(t);
        break;
    case 1:
        Obj_FreeAll(t);
        break;
    }
}

void func_00599E80(void) {
    func_0034AA60();
    D_0023C0EC = 1;
    D_0023C0E8 = 1;
}
