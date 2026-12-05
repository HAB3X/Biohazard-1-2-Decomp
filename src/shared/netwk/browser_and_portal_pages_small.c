/* NETWK.BIN: short functions of the browser and portal pages. */
#include "common.h"
#include "mh1/types.h"
#include "mh1/g_alias.h"

int func_005D5960();
extern s8 D_0023BD3C;
extern s8 D_0023C088;
int Disp_Start_PullDown();

void BsRetValOnly(void) {
}

void func_00567200(void) {
    func_005D5960();
}

void func_00567910(void) {
}

void func_00567B60(void) {
    D_0023BD3C = 0;
}

void func_0056C780(void) {
}

void BsParseCancel(void) {
    D_0023C088 = 0;
}

extern char *D_005E2F40[];
extern char *D_005E2E40[];
extern char *bs_strtbl_err_dialog_g[];
extern char *D_005E2C30[];
extern char *D_005E2510[];
extern char *D_23B5C0[2];
extern char *D_005E2578[];
extern char *D_23B5F0[2];

// src: MH1 0x005B6B90 (the code of BsStrtblGet)
char *func_00574A10(int kind, int idx) {
    switch (kind) {
    case 2:
        return D_005E2510[idx];
    case 3:
        return D_005E2578[idx];
    case 4:
        return D_23B5C0[idx];
    case 5:
        return D_005E2C30[idx];
    case 6:
        return D_005E2E40[idx];
    case 7:
        return D_005E2F40[idx];
    case 8:
        return GV(D_23B5F0, bs_strtbl_err_dialog_g)[idx];
    }
    return 0;
}

s32 tagAct_200(void) {
    Disp_Start_PullDown();
    return 0;
}

void func_005897E0(void) {
}
