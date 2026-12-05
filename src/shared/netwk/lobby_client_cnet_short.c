/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, lobby client (cnet)). */
#include "mh1/lbnet.h"
#include "netwk_ver.h"

int func_00556C90();
int cnLBS_Init_LobbyBgProcess();
int cnLBS_Init_LobbyBgBurstProcess();
int _cnet_Return_CallBack();
int __cnet_SetEntryFloorInfo();
int __cnet_ClearEntryFloorInfo();
int __cnet_Recv_Byte();

void func_00556C60(void) {
    if (CNET_F1(u8, 0xE38) != 0) {
        func_00556C90();
    }
}

void SetSendCommand(void *, s32);
void SetSendData8(void *, s32);
void SetSendCommandLen(void *);
void Write_Socket(void *);

void func_00557020(s32 a, s32 b) {
    SetSendCommand(&send_work, BY_GAME(0x25, 0x29));
    SetSendData8(&send_work, a);
    SetSendData8(&send_work, b);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

s32 reset_net_session_state(void) {
    CNET_F1(s32, 0x0) = 0;
    CNET_F1(s8, 0x14) = 0;
    CNET_F1(s32, 0x4) = 0;
    CNET_F1(s32, 0x8) = 0;
    CNET_F1(s16, 0x10) = 0;
    CNET_F1(s16, 0x12) = 0;
    CNET_F1(s32, 0xC) = 0;
    CNET_F1(s8, 0x1469) = 0;
    cnLBS_Init_LobbyBgProcess();
    cnLBS_Init_LobbyBgBurstProcess();
    return 0;
}

void func_00559D40(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(0);
    }
    _cnet_Return_CallBack(0);
}

void func_00559D80(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_ClearEntryFloorInfo(0);
    }
    _cnet_Return_CallBack(0);
}

void func_0055A470(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(1);
    }
    _cnet_Return_CallBack(0);
}

void func_0055AE20(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

typedef struct { s8 b[0x6A]; } NetSlotName;
extern NetSlotName D_0064CA2A[];
extern u8 D_0064C5C0[], D_0064C5C1[];
extern s32 D_0064C5A4[];
extern void (*D_0064C5A0[])(void);
void func_0055DB40(void);

s32 create_slot_sm_arm(NetSlotName *name, s32 arg) {
    D_0064CA2A[0] = *name;
    if (D_0064C5C0[0] == 0) {
        D_0064C5A4[0] = arg;
        D_0064C5C0[0] = 1;
        D_0064C5A0[0] = func_0055DB40;
        D_0064C5C1[0] = 0;
        return 0;
    }
    return -1;
}

void func_0055AFE0(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

void func_0055B600(void) {
    u8 sp1F;

    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_Recv_Byte(&sp1F);
        CNET_F1(u8, 0x9254) = sp1F;
    }
    _cnet_Return_CallBack(0);
}

void func_0055B730(void) {
    u8 sp1F;

    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_Recv_Byte(&sp1F);
        CNET_F1(u8, 0x9255) = sp1F;
    }
    _cnet_Return_CallBack(0);
}
