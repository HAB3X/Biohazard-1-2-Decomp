/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: outbreak, online front end). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;
extern s32 D_003065F4[];

extern s8 D_0062E64A[];
extern s8 D_0062E64B[];
int func_00540500();
int func_005407F0();
int func_00541270();
int func_005D0110();
int snap_submodule_init_0x337d40();
extern s32 D_0062DCD0[];
extern s32 D_0062EB70[];
extern s32 D_0062EB74[];
extern s8 D_0062EBA8[];
extern s32 D_0062EB9C[];

void set_top_menu_state_4(void) {
    D_0062E64B[0] = 0;
    D_0062E64A[0] = 4;
}

void func_005404A0(void) {
    func_00540500();
}

void func_005407D0(void) {
    func_005407F0();
}

void func_005407E0(void) {
    func_00541270();
}

void func_00540CB0(void) {
    func_005D0110();
}

void func_00542DD0(void) {
    snap_submodule_init_0x337d40();
}

void func_005432A0(void) {

}

s32 func_00543F30(s32 arg0) {
    return (D_0062DCD0[0] & arg0) != 0;
}

void func_0054DE80(void) {

}

void timeout_counter_reset(void) {
    D_0062EB74[0] = 0;
    D_0062EB70[0] = 0xE10;
}

void func_00552740(void) {
    D_0062EBA8[0] = 1;
}

void progress_gauge_dismiss(void) {
    D_0062EB9C[0] = 0x437F0000;
}

s32 func_00552A60(void) {
    return D_003065F4[0] + 0x15540;
}

s32 func_00553370(void) {
    return 0;
}

s32 func_00553380(void) {
    return 0;
}
