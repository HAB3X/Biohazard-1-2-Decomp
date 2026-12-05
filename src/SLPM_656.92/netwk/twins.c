/* NETWK.BIN, File 2: functions only File 2 has whose code is that of a shared (File 1) function with other symbols
   or constants. */
#include "mh1/lbnet_proto.h"

extern s8 D_0062E230[];
extern u8 D_0062E7F8[];
extern s8 D_0062E64A[];
extern s8 f2_D_0062E24B[];
extern u8 D_005FE670[];
extern u8 f2_D_005FE688[];
extern u8 D_00696DD0[];
extern u8 D_006AE400[];
extern u8 *D_0023C090;
int __cnetSub_Set_BgProcess();
int func_0055F710(int);

/* func_0054DE90 (online_front_end_small.c) with another flag. */
void func_0054CF30(CNET_RES res) {
    if (D_0062E230[0] != 6 && D_0062E230[0] == 2 && f2_D_0062E24B[0] == 0) {
        f2_D_0062E24B[0] = 1;
        cnLBS_Get_ServerMessage(D_0062E7F8);
    }
}

/* func_0055FA80 (cnlbsg.c) sending func_0055F710's command. */
int func_0055F620(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055F710(arg0);
        return slot;
    }
    return -1;
}

/* BsPoster04_PostData4 (lb_z50.c): the browser's next step. */
void f2_func_00561710(void) {
    D_0023C090[2]++;
}

/* func_005BA920 (online_results_and_rankings_small.c). */
void func_005A4A20(u8 *o) {
    s8 k = o[4];

    switch (k) {
    case 0:
        o[4] = k + 1;
    case 1:
        o[1] = 1;
        break;
    case 2:
        break;
    }
}

/* func_005BDD00 (online_results_and_rankings_small.c) with another table. */
void func_005B6620(void) {
    D_0062E64A[0] = 10;
    memset(D_00696DD0, 0, 0xC);
}

/* func_00542E90 (online_front_end_small.c), three more tables. */
void func_005CBC50(void) {
    memset(D_006AE400, 0, 0xC);
}

void func_005CE740(void) {
    memset(D_005FE670, 0, 0x18);
}

void func_005CFAB0(void) {
    memset(f2_D_005FE688, 0, 0x18);
}
