/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: outbreak, online results and rankings). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

extern s8 D_0062E243[];
extern s8 D_0062E244[];
extern s8 D_0062E659[];
extern u8 D_0062E65B[];
extern s8 D_0062E23E[];
extern s8 D_0062E23F[];
extern s8 D_0062E240[];
extern s8 D_0062E241[];
extern s8 D_0062E245[];
extern s8 D_0062E230[];
extern s8 D_0062E242[];
extern s8 D_0062E64A[];
extern u8 D_0023BD3C;
int clr_move_work();
int func_005BDD00();

s32 func_005A7C90(void) {
    if (func_00543F50() != 0) {
        D_0062E244[0] = 0;
        D_0062E243[0] += 1;
        return 1;
    }
    return 0;
}

void func_005A98C0(void) {
    if (D_0062E65B[0] == 0x1F) {
        D_0062E65B[0] = 0;
        if (D_0062E659[0] == 2) {
            D_0062E659[0] += 1;
        }
    }
}

void set_prompt_state(s8 arg0) {
    D_0062E245[0] = arg0;
    D_0062E240[0] = 0;
    D_0062E23E[0] = 4;
    D_0062E23F[0] = 1;
    D_0062E241[0] = 0;
}

void func_005AF9F0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xB)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005AFA40(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xD)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005AFB80(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xF)) {
        D_0062E65B[0] = 0;
        if (D_0062E230[0] != 6) {
            D_0062E240[0] += 1;
        }
    }
}

void func_005B3180(void) {
    if (D_0062E230[0] != 6) {
        D_0062E242[0] += 1;
    }
}

void reset_lobby_sm_flags(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E64A[0] = 9;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
}

void func_005BC370(void) {
    if (D_0023BD3C != 0) {
        func_005BDD00();
        return;
    }
    clr_move_work();
}
