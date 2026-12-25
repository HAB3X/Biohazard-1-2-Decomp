/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > cnlbse.c */
/* NETWK.BIN: what the game says to the lobby server, and how it reads the answers, about plazas, lobbies, rooms and
   annexes (the online world is plazas, each with lobbies, each with rooms; an annex is a side area). Words used here:
     - a packet is one message sent over the network; each request the game sends starts with its command number
       (SetSendCommand), then its data, and gets a sequence number (its place in the order sent).
     - a request slot holds a request waiting for its answer, with its callback: the function the asker gave, which
       is run with the answer.
     - a burst job is a job of several messages, run a step at a time over the frames (the login is job 0, setting
       up a new room job 6).
   What is here:
     - plazas, lobbies and rooms: asking for their counts, names, numbers of players, status and descriptions
       (__cnet_SendReq_PieceCount on), going in and out of them, and the answers with their member lists.
     - a new room: making it, then job 6 (__cnet_bgProg_RoomSetRule) sends its name, password and rules.
     - the match entry lists (the players waiting to start a game in a room), and their answers and notices.
     - the login: cnLBS_LoginLobbyServer starts it; the answers with the user id, the first data and the patch data,
       and the echoes the server sends back to time the line.
     - downloads: asking for a part of a file (__cnet_SendReq_DlData).

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbse.c. __cnet_SendReq_PieceCount, __cnet_SendReq_PieceName,
   __cnet_SendReq_PieceJoinUser and __cnet_SendReq_PieceStatus are from its Monster Hunter G files
   src/mhg/lobby/cnet/cnlbse_p15.c, cnlbse_p16.c, cnlbse_p34.c and cnlbse_p35.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"
#include "lobby_talking_to_the_server_decls.h"
#include "cnlbse_decls.h"
#include "capcom/lobby_cmd.h"

/* The server's answer to saving the player's short details (mini data): passes the result to the request's callback.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerMiniDataRegist(void) {
    _cnet_Return_CallBack(0);
}

/* _cnet_CallBack_Result_RoomSetFinish: _cnet_ stands for lobby client.
   The server's answer to the last setting of a new room (job 6): marks the step done (1) or failed (2).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A83A0
void _cnet_CallBack_Result_RoomSetFinish(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[6].res = 1;
        return;
    }
    CnetSys_w.burst[6].res = 2;
}

/* Reads the answer about the game being joined; there is nothing in it to read.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8FC0
void __cnet_Recv_GameJoin(void) {
}

/* Reads a count of plazas, lobbies or rooms from the answer.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8FD0
void __cnet_Recv_NumOfPiece(u16 *d) {
    GetRecvData16(d, recv_work);
}

/* _cnet_RecvFromLbs_AnswerAnnexEntry: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer to going into the annex: passes the result to the request's callback.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerAnnexEntry(void) {
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerAnnexMember: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer with the annex's members: reads them and tells the request's callback.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A94A0 (same shape as MH1's _cnet_RecvFromLbs_AnswerAnnexMember; calls __cnet_Recv_AnnexMember)
void _cnet_RecvFromLbs_AnswerAnnexMember(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_AnnexMember();
    }
    _cnet_Return_CallBack(0);
}

/* Someone came into the annex: reads who it was.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9530
void _cnet_RecvFromLbs_NoticeAnnexCommer(void) {
    _sub_InOutRoomMember(4);
}

/* The server's answer with the lobby's members: reads them and tells the request's callback.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A96C0 (same shape as MH1's _cnet_RecvFromLbs_AnswerLobbyMember; calls __cnet_Recv_LobbyMember)
void _cnet_RecvFromLbs_AnswerLobbyMember(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_LobbyMember();
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_NoticeLobbyLeaver: _cnet_RecvFromLbs_ stands for message from the lobby server.
   Someone left the lobby: reads who it was.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9860
void _cnet_RecvFromLbs_NoticeLobbyLeaver(void) {
    _sub_InOutRoomMember(1);
}

/* Someone came into the lobby: reads who it was.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9870
void _cnet_RecvFromLbs_NoticeLobbyCommer(void) {
    _sub_InOutRoomMember(0);
}

/* Asks to go into the annex (LOBBY_CMD_ANNEX_ENTRY, 0x6210); the callback gets the server's answer. Returns the
   request's slot, or -1 when no slot is free. MH1's cnLBS_Read_TimingValue has the same shape but asks something else.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9E70 (cnLBS_Read_TimingValue) has the same shape (it sends 0x6890)
int Annex_RequestEntry(int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_AnnexEntry();
        return slot;
    }
    return -1;
}

/* __cnet_SendReq_AnnexEntry: __cnet_SendReq_ stands for request to the lobby server.
   Sends the request to go into the annex (0x6210). Returns the packet's sequence number.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: guess in Capcom's pattern; MH1 0x005A9F50 has the same shape (it sends 0x6890)
int __cnet_SendReq_AnnexEntry(void) {
    int cmd = SetSendCommand(&send_work, LOBBY_CMD_ANNEX_ENTRY) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* _cnet_RecvFromLbs_RequestConnectionPair: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server asks for the login key: keeps its number and answers with the coded key and password.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005AA590
void _cnet_RecvFromLbs_RequestConnectionPair(void) {
    GetRecvData16(CNWP(0xFEE), &recv_work);
    __cnet_SendSet_ConnectionPair();
}

/* _cnet_RecvFromLbs_RequestFirstData: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server asks for the login's first data: sends echoes first when the line is to be timed, else the data.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA5C0
void _cnet_RecvFromLbs_RequestFirstData(void) {
    if (CNW(u8, 0x1034) != 0) {
        __cnet_SendReq_EchoPacket();
        return;
    }
    __cnet_SendSet_FirstData();
}

/* cnLBS_Send_UserMiniData: cnLBS_ stands for lobby server request.
   Saves the player's short details (mini data) on the server. Returns the request's slot, or -1 when no slot is free.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005AA790
int cnLBS_Send_UserMiniData(int data, int len, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendSet_MiniDataRegist(data, len);
        return slot;
    }
    return -1;
}

/* cnLBS_Read_MatchEntryJoinUser: cnLBS_ stands for lobby server request.
   Asks the server which players wait to start a game in a room (the match entry); the callback gets the answer. Returns
   the request's slot, or -1 when no slot is free.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A5070 (same shape as cnLBS_Read_RoomJoinInfo)
int cnLBS_Read_MatchEntryJoinUser(int room, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_MatchEntryUser(room);
        return slot;
    }
    return -1;
}

int __cnet_SendReq_RoomSetName();
int __cnet_SendReq_RoomSetPassword();
int __cnet_SendReq_RoomSetRule();

/* Job 6's steps, run once a frame while a new room is set up: sends the room's name, its password (when there is one
   and the server allows it) and each rule the server allows to be set, then says it is finished and reports how it went
   to the job's callback (0 done, -1 failed). Outbreak keeps the room's settings (rule) where MH1 keeps CNET_RULE,
   without the description: the name, the password and the chosen value of each rule. The number of rules is
   ruletbl.unk_0x2, which ends the loop here.

   Steps (b->x21): 0 name and password; 2 the rules; 4 says it is finished; 5 waits for the answer and reports. Steps 1
   and 3 are not used.
   Name: from Monster Hunter 1's symbols.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void __cnet_bgProg_RoomSetRule(void) {
    CNET_RES res;
    s32 i;
    CNET_BURST *const b = &CnetSys_w.burst[6];
    void (*cb)();

    if (b->state != 0) switch (b->x21) {
    case 0:
        /* 0: send the name, and the password when there is one and it is allowed. */
        b->x21 = 2;
        b->res = 0;
        __cnet_SendReq_RoomSetName(CnetSys_w.rule.name);
        if (CnetSys_w.rule.pass[0] != 0 && CnetSys_w.ruletbl.pw_perm == 1) {
            __cnet_SendReq_RoomSetPassword(CnetSys_w.rule.pass);
        }
        break;
    case 2:
        /* 2: send each rule the server allows to be set. */
        b->x21 = 4;
        for (i = 0; i < CnetSys_w.ruletbl.unk_0x2; i++) {
            if (CnetSys_w.ruletbl.e[i].perm == 1) {
                __cnet_SendReq_RoomSetRule(i & 0xFF, CnetSys_w.rule.pick[i]);
            }
        }
        break;
    case 1:
    case 3:
        break;
    case 4:
        /* 4: say the settings are finished (the answer comes to _cnet_CallBack_Result_RoomSetFinish). */
        b->x21++;
        cnLBS_Set_RoomRuleFinish(_cnet_CallBack_Result_RoomSetFinish);
        break;
    case 5:
        /* 5: once the answer is in, end the job and report 0 (done) or -1 (failed). */
        if (b->res == 1) {
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            cb = b->cb;
            cb(res, &res, b);
        } else if (b->res == 2) {
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            cb = b->cb;
            cb(res, &res, b);
        }
        break;
    }
}

/* Asks for the name of one of a rule's choices (LOBBY_CMD_RULE_CHOICE_NAME, 0x6608). Returns the packet's sequence
   number.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8F20 (same shape as MH1's __cnet_SendReq_RuleControl; sends 0x6608 ATTRDESCRIPT (query))
int RoomRule_AskChoiceName(int room, int rule, int choice) {
    int seq = SetSendCommand(&send_work, LOBBY_CMD_RULE_CHOICE_NAME) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendData8(&send_work, rule);
    SetSendData8(&send_work, choice);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RoomSetPassword: __cnet_SendReq_ stands for request to the lobby server.
   Sends the new room's password (request 0x660A). Returns the packet's sequence number.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A91F0 (same shape as MH1's __cnet_SendReq_RoomSetName)
int __cnet_SendReq_RoomSetPassword(int password) {
    int seq = SetSendCommand(&send_work, LOBBY_CMD_ROOM_SET_PASSWORD) & 0xFFFF;
    SetSendStringData2(&send_work, password, strlen(password) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RoomSetRule: __cnet_SendReq_ stands for request to the lobby server.
   Sends the choice for one rule of the new room (request 0x660B). Returns the packet's sequence number.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int __cnet_SendReq_RoomSetRule(int rule, int choice) {
    int seq = (u16)SetSendCommand(&send_work, LOBBY_CMD_ROOM_SET_RULE);

    SetSendData8(&send_work, rule);
    SetSendData8(&send_work, choice);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Jumps straight to a chosen plaza, lobby and room (request 0x6209). Returns the packet's sequence number.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: guess in Capcom's pattern: sends 0x6209; MH1 has no such function (same shape as MH1 0x005A8F20)
int __cnet_SendReq_AppointJump(int plaza, int lobby, int room) {
    int seq = SetSendCommand(&send_work, LOBBY_CMD_APPOINT_JUMP) & 0xFFFF;
    SetSendData16(&send_work, plaza);
    SetSendData16(&send_work, lobby);
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RoomSetName: __cnet_SendReq_ stands for request to the lobby server.
   Sends the new room's name (request 0x6609). Returns the packet's sequence number.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A91F0 (same shape as MH1's __cnet_SendReq_RoomSetName)
int __cnet_SendReq_RoomSetName(int name) {
    int seq = SetSendCommand(&send_work, LOBBY_CMD_ROOM_SET_NAME) & 0xFFFF;
    SetSendStringData2(&send_work, name, strlen(name) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RuleControl: __cnet_SendReq_ stands for request to the lobby server.
   Asks for the values of one choice of a room's rule (request 0x660E). Returns the packet's sequence number.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8F20 (same shape as MH1's __cnet_SendReq_RuleControl; sends 0x660E ATTRATTRIB (query))
int __cnet_SendReq_RuleControl(int room, int rule, int choice) {
    int seq = SetSendCommand(&send_work, LOBBY_CMD_RULE_CONTROL) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendData8(&send_work, rule);
    SetSendData8(&send_work, choice);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for one part of a file being downloaded (request 0x6882): the file's number, where the part starts and how many
   bytes it holds. Returns the packet's sequence number.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: guess in Capcom's pattern: sends 0x6882; MH1 has no such function (same shape as MH1 0x005A8F20)
int __cnet_SendReq_DlData(int file, int offset, int length) {
    int seq = SetSendCommand(&send_work, LOBBY_CMD_DL_DATA) & 0xFFFF;
    SetSendData8(&send_work, file);
    SetSendData32(&send_work, offset);
    SetSendData32(&send_work, length);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks how many plazas (kind 0, request 0x6203), lobbies (1, 0x6301) or rooms (2, 0x6401) there are. Returns the
   packet's sequence number.
   Name: from Monster Hunter 1's symbols.

   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MHG 0x005ACED0 (sends 0x6203, 0x6301 or 0x6401: the counts;
// __cnet_SendReq_PieceCount: __cnet_SendReq_ stands for request to the lobby server.
// MH1 puts __cnet_SendReq_PieceCount first in this run)
// Games: Both games.
// Versions: Japanese; not in File 1's PAL release.
int __cnet_SendReq_PieceCount(kind)
int kind; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LOBBY_CMD_PLAZA_COUNT) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LOBBY_CMD_LOBBY_COUNT) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LOBBY_CMD_ROOM_COUNT) & 0xFFFF;
        break;
    }
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the name of a plaza (kind 0, request 0x6204), lobby (1, 0x6302) or room (2, 0x6402). Returns the packet's
   sequence number.
   Name: from Monster Hunter 2's decomp.

   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MHG 0x005ACF80
int __cnet_SendReq_PieceName(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LOBBY_CMD_PLAZA_NAME) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LOBBY_CMD_LOBBY_NAME) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LOBBY_CMD_ROOM_NAME) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks how many players are in a plaza (kind 0, request 0x6205), lobby (1, 0x6303) or room (2, 0x6403). Returns the
   packet's sequence number.
   Name: from Monster Hunter 2's decomp.

   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MHG 0x005AD050
int __cnet_SendReq_PieceJoinUser(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LOBBY_CMD_PLAZA_JOIN_USER) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LOBBY_CMD_LOBBY_JOIN_USER) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LOBBY_CMD_ROOM_JOIN_USER) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the status of a plaza (kind 0, request 0x6206), lobby (1, 0x6304) or room (2, 0x6404). Returns the packet's
   sequence number.

   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MHG 0x005AD120
int __cnet_SendReq_PieceStatus(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LOBBY_CMD_PLAZA_STATUS) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LOBBY_CMD_LOBBY_STATUS) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LOBBY_CMD_ROOM_STATUS) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Leaves the plaza (kind 0, request 0x6306), lobby (1, 0x6408) or room (2, 0x6501) the player is in. Returns the
   packet's sequence number.
   Name: from Monster Hunter 1's symbols.

   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8B20
int __cnet_SendReq_PieceExit(kind)
int kind; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LOBBY_CMD_PLAZA_EXIT) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LOBBY_CMD_LOBBY_EXIT) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LOBBY_CMD_ROOM_EXIT) & 0xFFFF;
        break;
    }
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the description of a plaza (kind 0, request 0x620A), lobby (1, 0x6308) or room (2, 0x640D). Returns the
   packet's sequence number.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A88F0
int __cnet_SendReq_PieceExplain(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LOBBY_CMD_PLAZA_EXPLAIN) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LOBBY_CMD_LOBBY_EXPLAIN) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LOBBY_CMD_ROOM_EXPLAIN) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Goes into a plaza (kind 0, request 0x6207), lobby (1, 0x6305) or room (2, 0x6406). Returns the packet's sequence
   number.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A89C0
int __cnet_SendReq_PieceEntry(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LOBBY_CMD_PLAZA_ENTRY) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LOBBY_CMD_LOBBY_ENTRY) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LOBBY_CMD_ROOM_ENTRY) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Reads a byte and a text from the answer.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ADD50 (same shape as __cnet_Recv_PieceName)
void __cnet_Recv_ByteString(void *a, void *b) {
    GetRecvDataString(b, GetRecvData8(a, recv_work));
}

/* __cnet_SendReq_RoomEntry: __cnet_SendReq_ stands for request to the lobby server.
   Goes into a room with its password (request 0x6406). Returns the packet's sequence number.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8A90
int __cnet_SendReq_RoomEntry(int room, int password) {
    int seq = SetSendCommand(&send_work, LOBBY_CMD_ROOM_ENTRY) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendStringData2(&send_work, password, strlen(password) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Reads a plaza's, lobby's or room's number (16 bits) and then its name (a text, its length first) from the answer.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8FE0
void __cnet_Recv_PieceName(void *a, void *b) {
    GetRecvDataString(b, GetRecvData16(a, recv_work));
}

/* Reads two halfwords (2-byte numbers) from the answer.
   Name: from Monster Hunter 1's symbols.

   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005A9020 (same shape as __cnet_Recv_WordWord)
void __cnet_Recv_PieceJoinUser(a0, a1)
void *a0;
void *a1; {
    GetRecvData16(a1, GetRecvData16(a0, recv_work));
}

/* Reads a number and a status byte from the answer.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A90B0
void __cnet_Recv_PieceStatus(void *a, void *b) {
    GetRecvData8(b, GetRecvData16(a, recv_work));
}

/* Reads a plaza's, lobby's or room's number (16 bits) and then its description (a text, its length first) from the
   answer.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A90F0
void __cnet_Recv_PieceExplain(void *a, void *b) {
    GetRecvDataString(b, GetRecvData16(a, recv_work));
}

/* __cnet_SendReq_RoomCreate: __cnet_SendReq_ stands for request to the lobby server.
   Makes a new room (request 0x6407). Returns the packet's sequence number.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9180
int __cnet_SendReq_RoomCreate(int room) {
    int seq = SetSendCommand(&send_work, LOBBY_CMD_ROOM_CREATE) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The answer to, or notice of, 0x640F: keeps its three halfwords.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A93E0
void _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser(void) {
    if (CnetSys_w.rres == 0) {
        GetRecvData16(CNWP(0x302F4), GetRecvData16(CNWP(0x302F2), GetRecvData16(CNWP(0x302F0), &recv_work)));
    }
    _cnet_Return_CallBack(0x22);
}

/* _cnet_RecvFromLbs_BothAnnexJoinUser: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The number of players in the annex: keeps it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9460
void _cnet_RecvFromLbs_BothAnnexJoinUser(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_Word(CNWP(0x302FC));
    }
    _cnet_Return_CallBack(0x23);
}

/* cnLBS_Get_MatchEntryJoinUser: cnLBS_ stands for lobby server request.
   Gives a room's two counts of players waiting to start a game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9900
int cnLBS_Get_MatchEntryJoinUser(idx, a, b)
int idx;
u16 *a;
u16 *b; {
    if (idx != 0) {
        *a = CnetSys_w.room[(u16)idx - 1].ma;
        *b = CnetSys_w.room[(u16)idx - 1].mb;
    }
    return 0;
}


/* Empties the annex's member list and asks for it; cb is the callback. Returns the request's slot, or -1 when no slot
   is free.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int Annex_RequestMemberList(int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        memset(CnetSys_w.annex_member, 0, sizeof(CnetSys_w.annex_member));
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_AnnexMember();
        return slot;
    }
    return -1;
}

/* _cnet_RecvFromLbs_AnswerMatchEntryUser: _cnet_RecvFromLbs_ stands for message from the lobby server.
   A room's two counts of players waiting to start a game: stores them in the room table.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: stores them in the room table.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9940
void _cnet_RecvFromLbs_AnswerMatchEntryUser(void) {
    u16 id;

    if (CnetSys_w.rres == 0) {
        GetRecvData16(&CnetSys_w.room[id - 1].mb,
            GetRecvData16(&CnetSys_w.room[id - 1].ma, GetRecvData16(&id, recv_work)));
        CnetSys_w.room[id - 1].flags |= 0x40;
        CnetSys_w.last_id = id;
    }
    _cnet_Return_CallBack(0x21);
}

/* _cnet_RecvFromLbs_NoticeMatchEntryUser: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The counts of players waiting to start a game changed in the player's room: stores them in the room table.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9A00
void _cnet_RecvFromLbs_NoticeMatchEntryUser(void) {
    int id;

    if (CnetSys_w.rres == 0) {
        id = CNW(u8, 0x4060);
        GetRecvData16(&CnetSys_w.room[id - 1].mb, GetRecvData16(&CnetSys_w.room[id - 1].ma, recv_work));
        CnetSys_w.last_id = id;
    }
    _cnet_Return_CallBack(0x21);
}

/* A player of the player's room is waiting to start a game: keeps the player's id and type as the room's one member.
   Only a notice with id 0x4060 counts.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: keeps the user's id and type as the room's one member.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9C00
void _cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList(void) {
    u16 id;
    int p;
    u8 *member;

    if (CnetSys_w.rres == 0) {
        memset(CnetSys_w.extra_member, 0, CNET_MEMBER_SIZE);
        p = GetRecvData16(&id, recv_work);
        if (id != CNW(u8, 0x4060)) {
            return;
        }
        member = CnetSys_w.room_member;
        CnetSys_w.n_room_member = 1;
        GetRecvData8(member + CNET_USER_SIZE, GetRecvDataOption3(member, 8, p));
    }
    _cnet_Return_CallBack(0x28);
}

/* cnLBS_Init_LoginLobbyServer: cnLBS_ stands for lobby server request.
   Empties the request and job slots, the place the player is in and the battle result, before a login.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA0F0
void cnLBS_Init_LoginLobbyServer(void) {
    CNW(s32, 8) = 0;
    CnetSys_w.active = 0;
    memset(CnetSys_w.bg, 0, sizeof(CnetSys_w.bg));
    memset(CnetSys_w.burst, 0, sizeof(CnetSys_w.burst));
    memset(CNWP(0x4058), 0, 0xA);
    memset(&CnetSys_w.batres, 0, 0x84);
}

/* Starts a login to the lobby server as job 0: keeps the login settings, clears the login's notes, echo timings and
   buffers, and gives the job its callback. Returns 0 when started, -1 when a login is already running.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA170
int cnLBS_LoginLobbyServer(CNET_LOGIN cfg, int cb) {
    if (CnetSys_w.burst[0].state == 0) {
        CnetSys_w.login = cfg;
        CnetSys_w.x14 = 0;
        CnetSys_w.active = 1;
        CnetSys_w.echo_n = 0;
        CnetSys_w.echo_sum = 0;
        memset(&CnetSys_w.acct, 0, sizeof(CnetSys_w.acct));
        memset(CnetSys_w.login_users, 0, sizeof(CnetSys_w.login_users));
        CnetSys_w.xff0 = 0;
        CnetSys_w.xff4 = 0x1000;
        CnetSys_w.xff8 = CnetSys_w.loginbuf.b;
        memset(&CnetSys_w.warnmsg, 0, sizeof(CnetSys_w.warnmsg));
        memset(&CnetSys_w.loginbuf, 0, sizeof(CnetSys_w.loginbuf));
        CnetSys_w.burst[0].cb = (void *)cb;
        CnetSys_w.burst[0].state = 1;
        CnetSys_w.burst[0].x21 = 0;
        CnetSys_w.burst[0].run = 0;
        return 0;
    }
    return -1;
}

/* cnLBS_Set_LoginFirstData: cnLBS_ stands for lobby server request.
   Sets the first data the game sends after the login.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA2D0
int cnLBS_Set_LoginFirstData(CNET_FIRSTDATA *src) {
    CnetSys_w.firstdata = *src;
    return 0;
}

/* cnLBS_Send_LoginUserAccount: cnLBS_ stands for lobby server request.
   Logs in as the user id, with a handle (the name others see) and mini data; id 0 asks the server for a new user.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA310
int cnLBS_Send_LoginUserAccount(id, handle, mini)
char *id;
char *handle;
void *mini; {
    int n;

    memset(&CnetSys_w.acct, 0, sizeof(CnetSys_w.acct));
    strncpy(&CnetSys_w.acct.b[8], handle, strlen(handle));
    memcpy(&CnetSys_w.acct.b[0x1C], mini, 0xF0);
    if (id == 0) {
        strncpy(CnetSys_w.login_users[3].id, D_005F2E18 /* "******" */, 6);
        memset(&CnetSys_w.acct, 0, 8);
    } else {
        strncpy(CnetSys_w.login_users[3].id, id, 6);
        strncpy(&CnetSys_w.acct, id, 6);
    }
    n = strlen(handle);
    strncpy(CnetSys_w.login_users[3].handle, handle, n);
    CnetSys_w.login_users[3].handle[n] = 0;
    __cnet_SendReq_UserID();
    return 0;
}

/* cnetGet_Login_NoOfUserAccount: cnetGet_ stands for lobby client, get.
   Answers the number of users the login server sent back.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA430
u8 cnetGet_Login_NoOfUserAccount(void) {
    return CnetSys_w.n_login_user;
}

/* cnetGet_Login_DecideUserID: cnetGet_ stands for lobby client, get.
   Copies out the id of the user who logs in (the fourth entry of the user list).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA530
int cnetGet_Login_DecideUserID(char *d) {
    strcpy(d, CnetSys_w.login_users[3].id);
    return 0;
}

/* cnetGet_Login_DecideUserHandle: cnetGet_ stands for lobby client, get.
   Copies out the handle (the name others see) of the user who logs in.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA560
int cnetGet_Login_DecideUserHandle(char *d) {
    strcpy(d, CnetSys_w.login_users[3].handle);
    return 0;
}

/* An echo came back from the server (the game sends four to time the line): adds its time, sends the next echo, and
   after the fourth sends the first data with the average time.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: both senders take nothing, but the original loads t into the first argument register before each call;
   lbnet_proto.h declares them without a prototype, so passing t compiles.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005AA600
void _cnet_RecvFromLbs_AnswerEchoPacket(void) {
    int t = (CnetSys_w.rcnt * 0x10) & 0xFFFF;

    /* Add this echo's time (CnetSys_w.rcnt times 16). */
    CnetSys_w.echo_sum += t;
    CnetSys_w.echo_n++;
    /* Fewer than four back: send another. */
    if (CnetSys_w.echo_n < 4) {
        __cnet_SendReq_EchoPacket(t);
        return;
    }
    /* Four back: send the first data with the average. */
    CnetSys_w.firstdata.state[4] = (u32)CnetSys_w.echo_sum >> 2;
    __cnet_SendSet_FirstData(t);
}

/* The server's answer to the login's user id: gives the chosen id and handle to the login's callback (result 2), or
   reads the server's message and reports an error (7).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA6E0
void _cnet_RecvFromLbs_AnswerUserId(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        /* A good answer: keep the id and handle and tell the callback. */
        if (CnetSys_w.rres == 0) {
            __cnet_Recv_UserID();
            cnetGet_Login_DecideUserID(CnetSys_w.decide_id);
            cnetGet_Login_DecideUserHandle(CnetSys_w.decide_handle);
            res.val = 0;
            res.id = 2;
            CnetSys_w.burst[0].cb(res, &res);
            return;
        }
        /* An error: read the server's message and tell the callback. */
        __cnet_Recv_ServerMessage();
        res.val = -1;
        res.id = 7;
        CnetSys_w.burst[0].cb(res, &res);
    }
}

/* _cnet_RecvFromLbs_NoticePatchData: _cnet_RecvFromLbs_ stands for message from the lobby server.
   A part of a patch sent by the server: adds it to the download while a login is running.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005ACD60
void _cnet_RecvFromLbs_NoticePatchData(void) {
    if (CnetSys_w.burst[0].state != 0) {
        __cnet_Recv_PatchData();
    }
}

/* The entry types of the room's members (the answer to 0x6413): sets the type of each member listed, found by id.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList(void) {
    u8 id[8];
    u16 length;
    u8 count;
    u8 type;
    int next;
    s32 i;
    s32 j;

    if (CnetSys_w.rres == 0) {
        next = GetRecvData16(&length, recv_work);
        next = GetRecvData8(&count, next);
        if (count != 0) {
            /* For each member listed: its id and type; find the member with that id and set its type. */
            for (i = 0; i < count; i++) {
                memset(id, 0, 8);
                next = GetRecvDataOption3(id, 8, next);
                next = GetRecvData8(&type, next);
                for (j = 0; j < CNET_MEMBERS; j++) {
                    if (memcmp(id, CnetSys_w.room_member + j * CNET_MEMBER_SIZE, 8) == 0) {
                        CnetSys_w.room_member[j * CNET_MEMBER_SIZE + CNET_USER_SIZE] = type;
                    }
                }
            }
        }
    }
    _cnet_Return_CallBack(0);
}
