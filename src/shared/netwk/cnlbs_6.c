/* NETWK.BIN: File 1's lobby server requests that send a command with its arguments.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbs.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#include "common.h"
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"

/* Sends command 0x5a with a halfword and a byte; returns the packet's sequence number. */
int func_0055E2C0(int arg0, int arg1) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0x5a, 0x5E));

    SetSendData16(&send_work, arg0);
    SetSendData8(&send_work, arg1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Sends command 0x60 with a halfword and a byte; returns the packet's sequence number. */
int func_0055E350(int arg0, int arg1) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0x60, 0x64));

    SetSendData16(&send_work, arg0);
    SetSendData8(&send_work, arg1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Sends command 0x5e with a halfword and a byte; returns the packet's sequence number. */
int func_0055E3E0(int arg0, int arg1) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0x5e, 0x62));

    SetSendData16(&send_work, arg0);
    SetSendData8(&send_work, arg1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Sends command 0x5c with a halfword and a byte; returns the packet's sequence number. */
int LobbyPkt_Level1SetGroupInfo(int arg0, int arg1) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0x5c, 0x60));

    SetSendData16(&send_work, arg0);
    SetSendData8(&send_work, arg1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Outbreak's value: 0xCA (source: GV(0xB2, 0xD0)) */
// src: MH1 0x005A3470 (the code of MH1's __cnet_SendReq_PersonalDataChange; sends 0x6881 UNKN6881 (query))
int func_005D10B0(void) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0xCA, 0xCE)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x58 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int func_0055E250(int arg0) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x58, 0x5C)) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}
