/* NETWK.BIN: lobby server client connection requests.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbse.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#include "common.h"
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"

/* Outbreak's value: 0x62 (source: CNRR(0x65, 0xA5)) */
// src: MH1 0x005A8F20 (the code of MH1's __cnet_SendReq_RuleControl; sends 0x6608 ATTRDESCRIPT (query))
int LobbyPkt_TownMsgTo(int arg0, int arg1, int arg2) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x62, 0x66)) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendData8(&send_work, arg1);
    SetSendData8(&send_work, arg2);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x68 (source: CNRR(0x67, 0xA9)) */
// src: MH1 0x005A91F0 (the code of MH1's __cnet_SendReq_RoomSetName)
int func_0055E8A0(int arg0) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x68, 0x6C)) & 0xFFFF;
    SetSendStringData2(&send_work, arg0, strlen(arg0) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Sends command 0x6a with two bytes; returns the packet's sequence number. */
int func_0055E920(int arg0, int arg1) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0x6a, 0x6E));

    SetSendData8(&send_work, arg0);
    SetSendData8(&send_work, arg1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}
