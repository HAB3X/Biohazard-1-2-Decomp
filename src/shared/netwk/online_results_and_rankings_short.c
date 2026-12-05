/* NETWK.BIN: short functions of the online results and rankings screens. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"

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

void func_005AC3A0();
void func_005AC490();
void func_005AD5D0();
void func_005AEB10();
void join_room_router();
/* Runs the step byte 0xe of o selects. */
void roomlist_page_router(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        func_005AC3A0(o);
        break;
    case 1:
        func_005AC490(o);
        break;
    case 2:
        func_005AD5D0(o);
        break;
    case 3:
        join_room_router(o);
        break;
    case 4:
        func_005AEB10(o);
        break;
    }
}

void func_005AC6C0();
void func_005AC750();
void func_005ACA70();
void func_005ACCE0();
void func_005ACEE0();
/* Runs the step byte 0xf of o selects. */
void join_room_router(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        func_005AC6C0(o);
        break;
    case 1:
        func_005AC750(o);
        break;
    case 2:
        func_005ACA70(o);
        break;
    case 3:
        func_005ACCE0(o);
        break;
    case 4:
        func_005ACEE0(o);
        break;
    }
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

void func_005AFA90(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 0xC) {
        if (res.val == 0 || res.val == -1) {
            D_0062E65B[0] = 0;
            D_0062E240[0]++;
        }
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

void func_005AC0C0(void);
void enter_screen_mode(s32);

void func_005AFC50(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 0x12) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            func_005AC0C0();
        } else {
            enter_screen_mode(4);
        }
    }
}

void func_005B3180(void) {
    if (D_0062E230[0] != 6) {
        D_0062E242[0] += 1;
    }
}

extern u16 D_0062E682[], D_0062E684[];
void cnetGet_Room_LastRecvNumber(u16 *);
void cnLBS_Get_MatchEntryJoinUser(u16, u16 *, u16 *);

void func_005B3E10(NetResult res) {
    if (res.val == 0) {
        cnetGet_Room_LastRecvNumber((u16 *)((u8 *)&res + 6));
        cnLBS_Get_MatchEntryJoinUser(res.unk6, D_0062E682, D_0062E684);
    } else {
        D_0062E682[0] = 0;
        D_0062E684[0] = 0;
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
