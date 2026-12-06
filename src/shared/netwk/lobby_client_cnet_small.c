/* NETWK.BIN: short functions of the lobby server client. */
#include "common.h"
#include "mh1/lbnet.h"
#include "netwk_ver.h"

int func_00556880();
int __cnet_SendSet_LoginFinish();
int __cnet_SendSet_TelephoneNumber();
int func_00714A40();
int __cnet_SendSet_ChatMessage();

s32 cnLBS_Answer_LoginWarningMessage(void) {
    func_00556880();
    return 0;
}

s32 cnLBS_Send_LoginFinish(void) {
    __cnet_SendSet_LoginFinish();
    return 0;
}

void _cnet_RecvFromLbs_RequestTelephoneNumber(void) {
    __cnet_SendSet_TelephoneNumber();
}

void _cnet_RecvFromLbs_RequestPersonalDataRegist(void) {
}

typedef struct { u32 a[0x21]; } NetBlock84;
extern NetBlock84 D_0064CA94[];

void copy_39_dwords_to_0x6cc064(NetBlock84 *src) {
    D_0064CA94[0] = *src;
}

s32 func_005597A0(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x488C);
    return 0;
}

s32 func_00559E90(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x488E);
    return 0;
}

s32 func_0055A630(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x4890);
    return 0;
}

s32 cnetGet_Room_LastRecvNumber(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x90F8);
    return 0;
}

// src: MH1 0x005BF950 (the code of cnLBS_Get_RoomRuleAllocation)
int snapshot_area_data_block(unused, d)
int unused;
CNET_RULETBL *d;
{
    *d = CnetSys_w.ruletbl;
    return 0;
}

void func_0055C570(void) {
}

void func_0055C580(void) {
}

s32 cnLBS_Get_AllocationProgressCount(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x1032);
    return 0;
}

s32 func_0055EC90(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x32706);
    return 0;
}

/* Sends command 0xBD with a halfword; returns the packet's sequence number. */
int __cnet_Send_PatchLineCheck(int value) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0xBD, 0xC1));

    SetSendData16(&send_work, value);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

void _cnet_RecvFromLbs_NoticePatchFooter(void) {
}

void _cnet_RecvFromLbs_RequestRegurationVersion(void) {
}

void _cnet_RecvFromLbs_NoticeRegurationAddress(void) {
}

void _cnet_RecvFromLbs_AnswerRegurationData(void) {
    func_00714A40();
}

void resolve_local_room_password_storage(void) {
}

void read_local_room_wait_duration_halfword(void) {
    __cnet_SendSet_ChatMessage();
}

void func_00560F80(void) {
}
