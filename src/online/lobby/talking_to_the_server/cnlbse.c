/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > cnlbse.c */
/* NETWK.BIN: what the game says to the lobby server, and how it reads the answers, about plazas, lobbies, rooms and
   annexes (the online world is plazas, each with lobbies, each with rooms; an annex is a side area). Words used here:
     - a message's command number (0x6203 and the like) says what it asks or tells; include/capcom/lobby_cmd.h lists
       them. Each message the game sends also gets an order number (SetSendCommand counts them), so its answer can be
       matched to it.
     - a waiting request: the client keeps up to 128 requests waiting for their answers (request slots). Each holds the
       function the asker gave (its callback), which hears the answer: 0 when it went through, -1 when it failed.
     - an event: a numbered piece of news the lobby screens listen for. LobbyLogin_RunStep (online_front_end_small.c)
       says which screen code hears each number; a number with no listener is dropped.
     - a burst job is a job of several messages, run a step at a time, one step each frame (30 a second): the login is
       job 0, setting up a new room job 6.
     - CnetSys_w holds the lobby client's notes: the tables of plazas, lobbies and rooms, the member lists and the
       login's details.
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

/* The server's answer to saving the player's short profile (the details other players see): passes the result back to
   the code that asked. Runs when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerMiniDataRegist(void) {
    _cnet_Return_CallBack(0);
}

/* _cnet_CallBack_Result_RoomSetFinish: _cnet_ stands for lobby client.
   Hears the server's answer to "the new room's settings are all sent" and leaves the result for the room setup job
   (burst job 6): 1 when it went through, 2 when it failed; the job's last step reads it. Runs when that answer arrives,
   at the end of making a room.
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

/* Reads the answer about the game being joined; the answer holds nothing to read, so this does nothing. The game-join
   answer's reader (_cnet_RecvFromLbs_BothGameJoin) calls it when that answer arrives.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8FC0
void __cnet_Recv_GameJoin(void) {
}

/* Reads a count of plazas, lobbies or rooms (a 2-byte number) from the answer into d. Runs when the server answers how
   many there are, while the plaza, lobby or room list fills in.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8FD0
void __cnet_Recv_NumOfPiece(u16 *d) {
    GetRecvData16(d, recv_work);
}

/* _cnet_RecvFromLbs_AnswerAnnexEntry: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer to going into the annex: passes the result back to the code that asked. Runs when that answer
   arrives, after the player picks the annex.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerAnnexEntry(void) {
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerAnnexMember: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer with the list of players in the annex: reads the list when the answer is good, then passes the
   result back to the code that asked. Runs when that answer arrives, when the annex screen opens.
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

/* Someone came into the annex: reads who it was (kind 4 of _sub_InOutRoomMember: an arrival in the annex), and the
   annex screen adds them to its list (event 0x24). Runs when that message arrives (the lobby's table of message readers
   calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9530
void _cnet_RecvFromLbs_NoticeAnnexCommer(void) {
    _sub_InOutRoomMember(4);
}

/* The server's answer with the list of players in the lobby: reads the list when the answer is good, then passes the
   result back to the code that asked. Runs when that answer arrives.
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

/* Someone left the lobby: reads who it was (kind 1 of _sub_InOutRoomMember: kinds 0 and 1 are arrivals in and
   departures from the lobby, 2 and 3 a room, 4 and 5 the annex). Runs when that message arrives (the lobby's table of
   message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9860
void _cnet_RecvFromLbs_NoticeLobbyLeaver(void) {
    _sub_InOutRoomMember(1);
}

/* Someone came into the lobby: reads who it was (kind 0 of _sub_InOutRoomMember: an arrival in the lobby). Runs when
   that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9870
void _cnet_RecvFromLbs_NoticeLobbyCommer(void) {
    _sub_InOutRoomMember(0);
}

/* Asks the server to let the player into the annex (command 0x6210). The function cb hears the answer. Gives back the
   number of the waiting request, or -1 when all 128 are in use. Runs on the room screen's first step
   (Room_RequestTiming).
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
   Sends the message that asks to go into the annex (command 0x6210). Gives back the message's order number. Runs from
   Annex_RequestEntry.
   Name: worked out from what it does, in the pattern of Capcom's names for its neighbours.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: guess in Capcom's pattern; MH1 0x005A9F50 has the same shape (it sends 0x6890)
int __cnet_SendReq_AnnexEntry(void) {
    int cmd = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ANNEX_ENTRY, 0xD8)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* _cnet_RecvFromLbs_RequestConnectionPair: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server asks for the login key, early in the login. Keeps the 2-byte number it sends (CnetSys_w.xfee, which later
   mixes into every scrambled text: lbs_encode_ex), then answers with the coded key and password
   (__cnet_SendSet_ConnectionPair). Runs when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005AA590
void _cnet_RecvFromLbs_RequestConnectionPair(void) {
    GetRecvData16(CNWP(0xFEE), &recv_work);
    __cnet_SendSet_ConnectionPair();
}

/* _cnet_RecvFromLbs_RequestFirstData: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server asks for the login's first data (the game's version and the player's keyboard and network details), during
   the login. When the first byte of the login settings is set, the game first times the line with echoes (test messages
   the server sends straight back) and sends the data after them; otherwise it sends the data at once. Runs when that
   message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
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
   Saves the player's short profile (the details other players see, data bytes long) on the server. The function cb
   hears the answer. Gives back the number of the waiting request, or -1 when all 128 are in use. Runs when the player
   goes into a room, makes one or finishes the login.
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
   Asks the server which players in a room have signed up for the game about to start. The function cb hears the answer.
   Gives back the number of the waiting request, or -1 when all 128 are in use. Runs when the room list or room screen
   opens or refreshes.
   Name: from Monster Hunter 1's symbols.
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

/* Burst job 6, run one step each frame (30 a second) while a new room is set up. It sends the room's name, its password
   (when there is one and the server allows it) and each rule the server allows to be set, then says the settings are
   finished, and tells the job's callback how it went (0 done, -1 failed). The room's settings are the name, the
   password and the chosen value of each rule; the room rule table (from the server) says how many rules there are and
   which may be set. Runs after the player makes a room (create_slot_sm_arm starts it).
   Steps: 0 name and password; 2 the rules; 4 says it is finished; 5 waits for the answer and reports. Steps 1 and 3 do
   nothing: the job goes from 0 to 2 and from 2 to 4, so they are never reached.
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

/* Asks for the name of one choice of one rule of a room (command 0x6608), for example the name of a difficulty level.
   Gives back the message's order number. Runs while the room settings screen fills in each rule's choices
   (RoomRule_RequestChoiceName).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8F20 (same shape as MH1's __cnet_SendReq_RuleControl; sends 0x6608 ATTRDESCRIPT (query))
int RoomRule_AskChoiceName(int room, int rule, int choice) {
    int seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_RULE_CHOICE_NAME, 0x66)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendData8(&send_work, rule);
    SetSendData8(&send_work, choice);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RoomSetPassword: __cnet_SendReq_ stands for request to the lobby server.
   Sends the new room's password (command 0x660A). Gives back the message's order number. Runs at step 0 of making a
   room (__cnet_bgProg_RoomSetRule).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A91F0 (same shape as MH1's __cnet_SendReq_RoomSetName)
int __cnet_SendReq_RoomSetPassword(int password) {
    int seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_SET_PASSWORD, 0x6C)) & 0xFFFF;
    SetSendStringData2(&send_work, password, strlen(password) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RoomSetRule: __cnet_SendReq_ stands for request to the lobby server.
   Sends the choice for one rule of the new room (command 0x660B). Gives back the message's order number. Runs at step 2
   of making a room (__cnet_bgProg_RoomSetRule), once for each rule that may be set.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int __cnet_SendReq_RoomSetRule(int rule, int choice) {
    int seq = (u16)SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_SET_RULE, 0x6E));

    SetSendData8(&send_work, rule);
    SetSendData8(&send_work, choice);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_AppointJump: __cnet_SendReq_ stands for request to the lobby server.
   Asks to jump straight to a chosen plaza, lobby and room (command 0x6209), without going through each list. Gives back
   the message's order number. Runs when the game enters all three levels at once (LobbyReq_EnterLevels).
   Name: worked out from what it does, in the pattern of Capcom's names for its neighbours.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: guess in Capcom's pattern: sends 0x6209; MH1 has no such function (same shape as MH1 0x005A8F20)
int __cnet_SendReq_AppointJump(int plaza, int lobby, int room) {
    int seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_APPOINT_JUMP, 0x31)) & 0xFFFF;
    SetSendData16(&send_work, plaza);
    SetSendData16(&send_work, lobby);
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RoomSetName: __cnet_SendReq_ stands for request to the lobby server.
   Sends the new room's name (command 0x6609). Gives back the message's order number. Runs at step 0 of making a room
   (__cnet_bgProg_RoomSetRule).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A91F0 (same shape as MH1's __cnet_SendReq_RoomSetName)
int __cnet_SendReq_RoomSetName(int name) {
    int seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_SET_NAME, 0x6A)) & 0xFFFF;
    SetSendStringData2(&send_work, name, strlen(name) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RuleControl: __cnet_SendReq_ stands for request to the lobby server.
   Asks for the control values of one choice of a room's rule (command 0x660E; what the values hold is not known yet).
   Gives back the message's order number. Runs while the room settings screen fills in a rule
   (RoomRule_RequestChoiceValues).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8F20 (same shape as MH1's __cnet_SendReq_RuleControl; sends 0x660E ATTRATTRIB (query))
int __cnet_SendReq_RuleControl(int room, int rule, int choice) {
    int seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_RULE_CONTROL, 0x68)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendData8(&send_work, rule);
    SetSendData8(&send_work, choice);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for one part of a file being downloaded from the lobby server (command 0x6882): the file's number in the
   server's list, where the part starts (in bytes from the file's start) and how many bytes it holds. Gives back the
   message's order number. Runs each time the download job asks for the next part (cnLBS_Read_DlData).
   Name: worked out from what it does, in the pattern of Capcom's names for its neighbours.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: guess in Capcom's pattern: sends 0x6882; MH1 has no such function (same shape as MH1 0x005A8F20)
int __cnet_SendReq_DlData(int file, int offset, int length) {
    int seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_DL_DATA, 0xD0)) & 0xFFFF;
    SetSendData8(&send_work, file);
    SetSendData32(&send_work, offset);
    SetSendData32(&send_work, length);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_PieceCount: __cnet_SendReq_ stands for request to the lobby server.
   Asks how many plazas (kind 0, command 0x6203), lobbies (1, 0x6301) or rooms (2, 0x6401) there are. Gives back the
   message's order number. Runs when the plaza, lobby or room list opens.
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MHG 0x005ACED0 (MH1 puts __cnet_SendReq_PieceCount first in this run)
int __cnet_SendReq_PieceCount(kind)
int kind; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_PLAZA_COUNT, 0x35)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_LOBBY_COUNT, 0x49)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_COUNT, 0x7A)) & 0xFFFF;
        break;
    }
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_PieceName: __cnet_SendReq_ stands for request to the lobby server.
   Asks for the name of a plaza (kind 0, command 0x6204), lobby (1, 0x6302) or room (2, 0x6402), by its number. Gives
   back the message's order number. Runs while the plaza, lobby or room list fills in.
   Name: from Monster Hunter 1's symbols; the code follows Monster Hunter G's copy in the mh1-xbox decomp.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MHG 0x005ACF80
int __cnet_SendReq_PieceName(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_PLAZA_NAME, 0x37)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_LOBBY_NAME, 0x4B)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_NAME, 0x7C)) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_PieceJoinUser: __cnet_SendReq_ stands for request to the lobby server.
   Asks how many players are in a plaza (kind 0, command 0x6205), lobby (1, 0x6303) or room (2, 0x6403), by its number.
   Gives back the message's order number. Runs while the plaza, lobby or room list fills in.
   Name: from Monster Hunter 1's symbols; the code follows Monster Hunter G's copy in the mh1-xbox decomp.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MHG 0x005AD050
int __cnet_SendReq_PieceJoinUser(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_PLAZA_JOIN_USER, 0x39)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_LOBBY_JOIN_USER, 0x4D)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_JOIN_USER, 0x7F)) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_PieceStatus: __cnet_SendReq_ stands for request to the lobby server.
   Asks for the status byte of a plaza (kind 0, command 0x6206), lobby (1, 0x6304) or room (2, 0x6404), by its number;
   the lists show it (what each value stands for is not known yet). Gives back the message's order number. Runs while
   the plaza, lobby or room list fills in.
   Name: from Monster Hunter 1's symbols; the code follows Monster Hunter G's copy in the mh1-xbox decomp.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MHG 0x005AD120
int __cnet_SendReq_PieceStatus(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_PLAZA_STATUS, 0x3C)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_LOBBY_STATUS, 0x50)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_STATUS, 0x82)) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_PieceExit: __cnet_SendReq_ stands for request to the lobby server.
   Leaves the plaza (kind 0, command 0x6306), lobby (1, 0x6408) or room (2, 0x6501) the player is in. Gives back the
   message's order number. Runs when the player backs out of a plaza, lobby or room.
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8B20
int __cnet_SendReq_PieceExit(kind)
int kind; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_PLAZA_EXIT, 0x42)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_LOBBY_EXIT, 0x47)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_EXIT, 0x74)) & 0xFFFF;
        break;
    }
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_PieceExplain: __cnet_SendReq_ stands for request to the lobby server.
   Asks for the description of a plaza (kind 0, command 0x620A), lobby (1, 0x6308) or room (2, 0x640D), by its number.
   Gives back the message's order number. Runs while the plaza, lobby or room list fills in.
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A88F0
int __cnet_SendReq_PieceExplain(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_PLAZA_EXPLAIN, 0x3F)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_LOBBY_EXPLAIN, 0x53)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_EXPLAIN, 0x8F)) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_PieceEntry: __cnet_SendReq_ stands for request to the lobby server.
   Goes into a plaza (kind 0, command 0x6207), lobby (1, 0x6305) or room (2, 0x6406), by its number. Gives back the
   message's order number. Runs when the player picks a plaza or lobby (cnLBS_PlazaEntry, cnLBS_LobbyEntry).
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A89C0
int __cnet_SendReq_PieceEntry(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_PLAZA_ENTRY, 0x33)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_LOBBY_ENTRY, 0x45)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_ENTRY, 0x72)) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Reads one byte, then a text, from the answer: a rule's number and its caption, as the room settings screen shows
   them. Runs when the server answers with a rule's caption (_cnet_RecvFromLbs_AnswerRuleListHeadWord).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ADD50 (same shape as __cnet_Recv_PieceName)
void __cnet_Recv_ByteString(void *a, void *b) {
    GetRecvDataString(b, GetRecvData8(a, recv_work));
}

/* __cnet_SendReq_RoomEntry: __cnet_SendReq_ stands for request to the lobby server.
   Goes into a room with its password (command 0x6406). Gives back the message's order number. Runs when the player
   picks a room (and types its password, when it has one).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8A90
int __cnet_SendReq_RoomEntry(int room, int password) {
    int seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_ENTRY, 0x72)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendStringData2(&send_work, password, strlen(password) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Reads a plaza's, lobby's or room's number (a 2-byte number), then its name (a text, its length first), from the
   answer. Runs while the plaza, lobby or room list fills in.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A8FE0
void __cnet_Recv_PieceName(void *a, void *b) {
    GetRecvDataString(b, GetRecvData16(a, recv_work));
}

/* Reads a plaza's, lobby's or room's number, then how many players are in it (two 2-byte numbers), from the answer.
   Runs while the plaza, lobby or room list fills in.
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005A9020 (same shape as __cnet_Recv_WordWord)
void __cnet_Recv_PieceJoinUser(a0, a1)
void *a0;
void *a1; {
    GetRecvData16(a1, GetRecvData16(a0, recv_work));
}

/* Reads a plaza's, lobby's or room's number (a 2-byte number), then its status byte (what each value stands for is not
   known yet), from the answer. Runs while the plaza, lobby or room list fills in.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A90B0
void __cnet_Recv_PieceStatus(void *a, void *b) {
    GetRecvData8(b, GetRecvData16(a, recv_work));
}

/* Reads a plaza's, lobby's or room's number (a 2-byte number), then its description (a text, its length first), from
   the answer. Runs while the plaza, lobby or room list fills in.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A90F0
void __cnet_Recv_PieceExplain(void *a, void *b) {
    GetRecvDataString(b, GetRecvData16(a, recv_work));
}

/* __cnet_SendReq_RoomCreate: __cnet_SendReq_ stands for request to the lobby server.
   Makes a new room with the given number (command 0x6407). Gives back the message's order number. Runs when the player
   picks "make a room" (cnLBS_RoomCreate).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A9180
int __cnet_SendReq_RoomCreate(int room) {
    int seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ROOM_CREATE, 0x56)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The answer to, or news of, command 0x640F. When it is good, keeps the three 2-byte numbers it holds in CnetSys_w;
   nothing we have found reads them back, and what they count is not known yet. Then raises event 0x22 when it was news
   (no screen listens for 0x22, so nothing more happens) or passes the result back when it was an answer. Runs when that
   message arrives (the lobby's table of message readers calls it).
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
   The number of players in the annex, as an answer or as news: keeps it (Cnet_GetAnnexPlayerCount gives it out), then
   raises event 0x23, whose listener updates the annex screen's count, or passes the result back to the code that asked.
   Runs when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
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
   Gives the two player counts the server sent for a room's game about to start (into a and b; what each counts is not
   known yet), by the room's number (rooms count from 1). Room 0 gives nothing back. Always gives back 0. Runs when the
   room screens show who has signed up for the game.
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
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


/* Empties the annex's member list and asks the server for it again. The function cb hears the answer. Gives back the
   number of the waiting request, or -1 when all 128 are in use. Runs when the annex or room page asks for its member
   list.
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
   The answer with a room's two player counts for the game about to start: reads the room's number and the two counts
   into the room table, marks the counts as received (flag 0x40 of the room's entry), and notes the room as the last one
   changed, so the screens know which room to redraw. Then raises event 0x21 (the room screen reads the counts) or
   passes the result back to the code that asked. Runs when that message arrives (the lobby's table of message readers
   calls it).
   Name: from Monster Hunter 1's symbols.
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
   News that the two player counts for the game about to start changed in the player's own room: stores them in that
   room's entry (the player's room number is kept in CnetSys_w) and notes it as the last room changed. Then raises event
   0x21, so the room screen reads the counts. Runs when that message arrives (the lobby's table of message readers calls
   it).
   Name: from Monster Hunter 1's symbols.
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

/* News of a player in a room signing up for the game about to start: clears the spare member entry, then, only when the
   room number in the news is the player's own room (the number kept in CnetSys_w), keeps that player's 8-byte id and
   entry type (a byte; what each value stands for is not known yet) as the room's one member. Then raises event 0x28 (no
   screen listens for it) or passes the result back. Runs when that message arrives (the lobby's table of message
   readers calls it).
   Name: from Monster Hunter 1's symbols.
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

/* Clears the lobby client before a login: turns the connection's "active" mark off, empties all 128 waiting requests
   and the 12 burst jobs, forgets the plaza, lobby and room the player is in (10 bytes), and clears the battle result
   (0x84 bytes, 132). Runs at the first step of the login (LobbyLogin_RunStep).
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

/* Starts a login to the lobby server as burst job 0: keeps the login settings, clears the login's notes, the echo
   timings, the user list, the warning message and the 4,096-byte download space, and gives the job the function cb to
   hear how it went. Gives back 0 when it started, -1 when a login is already running. Runs when the login screen sends
   the login (LobbyLogin_RunStep).
   Name: from Monster Hunter 1's symbols.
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
   Keeps the first data the game sends during the login (the game's version text and the player's keyboard and network
   details). Always gives back 0. Runs during the login's first step (LobbyLogin_RunStep).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA2D0
int cnLBS_Set_LoginFirstData(CNET_FIRSTDATA *src) {
    CnetSys_w.firstdata = *src;
    return 0;
}

/* cnLBS_Send_LoginUserAccount: cnLBS_ stands for lobby server request.
   Logs in as one of the player's accounts: keeps its id, its handle (the name others see) and its short profile (0xF0
   bytes, 240), then sends the id. An id of 0 asks the server for a new account (the id is sent as "******"). The
   account logging in is kept as the fourth entry of the login's user list (the first three hold the accounts the server
   listed). Always gives back 0. Runs when the player picks an account on the login screen (AccountChoice_RunStep).
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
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
   Gives the number of accounts the server listed for this player (at most 3). Runs on the login screen's account choice
   (AccountChoice_RunStep).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA430
u8 cnetGet_Login_NoOfUserAccount(void) {
    return CnetSys_w.n_login_user;
}

/* cnetGet_Login_DecideUserID: cnetGet_ stands for lobby client, get.
   Copies out the id of the account logging in (the fourth entry of the login's user list, where
   cnLBS_Send_LoginUserAccount keeps it). Always gives back 0. Runs when the server accepts the account, at the end of
   the login.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA530
int cnetGet_Login_DecideUserID(char *d) {
    strcpy(d, CnetSys_w.login_users[3].id);
    return 0;
}

/* cnetGet_Login_DecideUserHandle: cnetGet_ stands for lobby client, get.
   Copies out the handle (the name others see) of the account logging in. Always gives back 0. Runs when the server
   accepts the account, at the end of the login.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AA560
int cnetGet_Login_DecideUserHandle(char *d) {
    strcpy(d, CnetSys_w.login_users[3].handle);
    return 0;
}

/* An echo (a test message the server sends straight back) came back, during the login: adds the time it took (the
   receive counter times 16; the unit is not known yet) to the total and sends the next echo; after the fourth it sends
   the first data with the average time. Runs when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Code note: both senders take no input, but the original passes the time to each; the shared list of these functions
   gives no input types, so passing it builds the same code.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005AA600
void _cnet_RecvFromLbs_AnswerEchoPacket(void) {
    int t = (CnetSys_w.rcnt * 0x10) & 0xFFFF;

    /* Add this echo's time: the receive counter times 16. */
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

/* _cnet_RecvFromLbs_AnswerUserId: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer to the account the player logs in as, at the end of the login. When it is good, keeps the
   account's id and handle and passes news 2 to the login job's function (CallBack_Event_Login), which keeps the id,
   name and details. Otherwise reads the server's message and passes a refusal with news 7, so the login screen shows
   that message. Runs when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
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
   A part of a patch (an update to the game's online code that the server sends at login): adds it to the download while
   the login job runs. Runs when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005ACD60
void _cnet_RecvFromLbs_NoticePatchData(void) {
    if (CnetSys_w.burst[0].state != 0) {
        __cnet_Recv_PatchData();
    }
}

/* The answer to command 0x6413: the entry type (a byte; what each value stands for is not known yet) of each player in
   the room who has signed up for the game. For each player listed it reads the 8-byte id and the type, finds the room
   member with that id and sets its type. Then passes the result back to the code that asked. Runs when that message
   arrives (the lobby's table of message readers calls it).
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
