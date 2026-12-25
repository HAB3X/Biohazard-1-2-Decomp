/* FILE 2 ONLY | online > lobby > talking to the server > lobby_server_requests_f2.c */
/* NETWK.BIN, File 2 (NETWK.BIN is the online part of the game, loaded when you go online): requests to the lobby server
   and the reading of its answers. The lobby server is Capcom's computer that holds the plazas, lobbies and rooms you
   meet other players in. Most functions here are handlers: the lobby server's message table (lobby_ptr_tables_f2.c)
   runs one when a message of its kind arrives, and it reads the message's numbers and texts in order
   (GetRecvData8/16/32 read a 1-, 2- or 4-byte number; each answers where the next one starts). Also the names and
   explanations of plazas and lobbies, the player records, the user search, chat, server notices and the download list.
   File 2's code names some places of the lobby client's notes (CnetSys_w) by their addresses: D_0064C4E8 is the
   login job's running mark (burst job 0's state: File 1's twins test CnetSys_w.burst[0].state), D_0064C608 the record
   job's (burst job 8, 0x120 bytes on) and D_0064C60A its count of answers, D_0064C696 the received message's category
   (2 an answer), D_0064C69A its size in bytes, D_0064C69C its error (0 for none), D_0064C69E the login key number and
   D_0064C6DC the receive counter.
   Games: File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"
#include "netwk_f2_screens.h"
#include "lobby_talking_to_the_server_f2_decls.h"
#include "lobby_server_requests_f2_decls.h"
#include "capcom/lobby_cmd.h"


int memcpy();           /* declared this way: the original loads the source before the length */
s32 Cnet_GetAnnexPlayerCount(s32 *);
void func_00557670(void);

/* File 2's records are 3 columns (0x118 bytes each, 0xC08 a row) at CnetSys_w + 0x33544. */
#define TWIN_RECORD(a, b) ((u8 *)&CnetSys_w + 0x33544 + (a) * 0xC08 + (b) * 0x118)
#define CNET_ROOM_SIZE 0x164
typedef struct { u8 pad0[0x4746]; u16 list[0x164 / 2]; } TwinRoomList;

/* Takes the files the server sent, when the download ends (LoginFinish_RunStep hands it to the download as the function
   to tell). When the download worked (res.val 0) it copies the download list's rows into the lobby's file list
   (gDownloadFiles) and each file's bytes into one work area (0x2100 bytes, 8,448, cleared first; each file starts at
   the next place that is a whole number of 64 bytes from the start), keeps where each file starts, and moves the
   screen's steps on. A failure (-1) only moves the steps on. Nothing happens on front end screen 6, the connection-lost
   screens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Download_TakeFiles(NetResult res) {
    u8 count;
    F2DlRow *rows;
    u8 *p;
    s32 i;

    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            cnLBS_Get_FileDownloadInfo(&count, &rows);
            for (i = 0; i < count; i++) {
                gDownloadFiles[i] = *rows;
                rows++;
            }
            memset((u8 *)gScreenWorkMem[0], 0, 0x2100);
            p = (u8 *)gScreenWorkMem[0];
            for (i = 0; i < count; i++) {
                memcpy(p, *(void **)&gDownloadFiles[i].f2, *(s32 *)&gDownloadFiles[i].f0);
                ((NetF2Work *)gNetFront)->file[i] = p;
                p = (u8 *)(((s32)p + *(s32 *)&gDownloadFiles[i].f0 + 0x3F) & -0x40);
            }
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else if (res.val == -1) {
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* Hears event 0x23 (the number of players in the annex has come): copies that number into gAnnexPlayerCount for the
   room screens to show. The name is a placeholder from before the value was known. The login (LobbyLogin_RunStep) sets
   it to hear that event.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void copy_lobby_halfword(void) {
    Cnet_GetAnnexPlayerCount(gAnnexPlayerCount);
}

/* File 2's reader for the server's request for the login key (command 0x6101), early in the login: keeps the one 2-byte
   number it sends (the login key number, which later mixes into every scrambled text), answers with the coded login key
   and password (__cnet_SendSet_ConnectionPair), then sends command 0x61A0 (func_00557670). Runs when that message
   arrives (the lobby's table of message readers calls it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Cnet_SendConnPair(void) {
    GetRecvData16(D_0064C69E, recv_work);
    __cnet_SendSet_ConnectionPair();
    func_00557670();
}

/* Cnet_TakeEcho: Cnet_ stands for lobby client.
   File 2's reader for an echo coming back during the login (command 0x600E; an echo is a test message the server sends
   straight back): adds the echo's time (the receive counter, D_0064C6DC, times 16; the unit is not known yet) to a
   total and sends another echo, four in all. After the fourth it keeps the average of the four (D_00638E5C) as the
   line's delay, sends the first data and runs Cnet_SendAfterEchoTest. Runs when that message arrives (the lobby's table
   of message readers calls it).
   Name: worked out from what it does (as Monster Hunter's network library does).
   Games: File 2 only.
   Versions: Japanese. */
void Cnet_TakeEcho(void) {
    s32 t = (D_0064C6DC[0] * 0x10) & 0xFFFF;

    D_0064C6DE[0] += t;
    D_0064C6E0[0]++;
    if (D_0064C6E0[0] < 4) {
        __cnet_SendReq_EchoPacket(t);
        return;
    }
    D_00638E5C[0] = (u32)D_0064C6DE[0] >> 2;
    __cnet_SendSet_FirstData(t);
    Cnet_SendAfterEchoTest();
}

/* _cnet_RecvFromLbs_AnswerBillEstimate: _cnet_RecvFromLbs_ stands for message from the lobby server.
   Does nothing: the server's answer about the bill estimate (command 0x6142, the price of play time) is ignored. Runs
   when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols (its table of message readers has the same entries in the same order).
   Games: File 2 only.
   Versions: Japanese. */
void _cnet_RecvFromLbs_AnswerBillEstimate(void) {
}

/* Cnet_SendPhone: Cnet_ stands for lobby client.
   File 2's reader for the server's request for the telephone number (command 0x6102; the online service's accounts were
   tied to a telephone line): sends the number from the login settings. Runs during the login, when the server asks.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Cnet_SendPhone(void) {
    __cnet_SendSet_TelephoneNumber();
}

/* Does nothing: File 2's reader for the server's command 0x6189 (register the player's personal details), which File 2
   takes no action on. Runs when that message arrives (the lobby's table of message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_005565B0(void) {
}

/* File 2's reader for the server's request for the record of the game just played (command 0x6138): sends it
   (Lbs_AnswerMatchRecord), but only while the login job runs (D_0064C4E8, burst job 0's running mark), as File 1's
   _cnet_RecvFromLbs_RequestBattleResult does. Runs when the server asks, during a login.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lbs_SendMatchRecord(void) {
    if (D_0064C4E8[0] != 0) {
        Lbs_AnswerMatchRecord();
    }
}

/* File 2's reader for one row of the player's record (command 0x6145; the records screens show the rows). It acts while
   the record job runs (D_0064C608, burst job 8) and only on a good answer (category 2, no error). It reads which part
   and row it is, then the row's numbers (nine 4-byte numbers and one byte at fixed places of the row; what each counts
   is not known yet), into File 2's record table (3 parts, 0x118 bytes a row: 280). When the message is longer than 0x27
   bytes (39) it also reads the players listed under the row, two groups of three (for each a state byte, a team byte,
   an 8-byte id and a 16-byte handle). Every message counts one more answer for the job. The shared copy is
   _cnet_RecvFromLbs_AnswerPersonalRecordData in cnlbsg.c. Runs when that message arrives (the lobby's table of message
   readers calls it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Record_ReadPersonal(void) {
    u8 a;
    u8 b;
    int r;
    s32 i;
    u8 *p;

    if (D_0064C608[0] != 0) {
        if (D_0064C696[0] == 2 && D_0064C69C[0] == 0) {
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = TWIN_RECORD(a, b);
            p[0] = a;
            p[1] = b;
            r = GetRecvData8(p + 0xC, GetRecvData32(p + 8, GetRecvData32(p + 4, GetRecvData32(p + 0x10, r))));
            r = GetRecvData32(p + 0x1C, GetRecvData32(p + 0x18, GetRecvData32(p + 0x14, r)));
            r = GetRecvData32(p + 0x28, GetRecvData32(p + 0x24, GetRecvData32(p + 0x20, r)));
            if (D_0064C69A[0] > 0x27) {
                for (i = 0; i < 3; i++) {
                    r = GetRecvData8(p + 0x76 + i, GetRecvData8(p + 0x73 + i, r));
                    r = GetRecvDataOption3(p + 0x91 + i * 0x11, 0x10, GetRecvDataOption3(p + 0x79 + i * 8, 8, r));
                }
                for (i = 0; i < 3; i++) {
                    r = GetRecvData8(p + 0xC7 + i, GetRecvData8(p + 0xC4 + i, r));
                    r = GetRecvDataOption3(p + 0xE2 + i * 0x11, 0x10, GetRecvDataOption3(p + 0xCA + i * 8, 8, r));
                }
            }
        }
        D_0064C60A[0]++;
    }
}

/* File 2's reader for the rest of one row of the player's record (command 0x6146): while the record job runs, on a good
   answer only (the message's category is 2, an answer, and its error is 0), reads which part and row it is, then a text
   and six single bytes into that row (what they hold is not known yet). Every message counts one more answer for the
   job. The shared copy is _cnet_RecvFromLbs_AnswerPersonalRecordVide in cnlbsg.c. Runs when that message arrives (the
   lobby's table of message readers calls it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Record_ReadPersonalText(void) {
    u8 a;
    u8 b;
    int r;
    u8 *p;

    if (D_0064C608[0] != 0) {
        if (D_0064C696[0] == 2 && D_0064C69C[0] == 0) {
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = TWIN_RECORD(a, b);
            r = GetRecvData8(p + 0x6E, GetRecvData8(p + 0x6D, GetRecvDataString(p + 0x2C, r)));
            GetRecvData8(p + 0x72, GetRecvData8(p + 0x71, GetRecvData8(p + 0x70, GetRecvData8(p + 0x6F, r))));
        }
        D_0064C60A[0]++;
    }
}

/* Sends the lobby server command 0x61A0 with one byte (D_00638E42). Its answer brings two time limits (Notice_Read),
   but what the byte asks for is not known yet. Runs during the login, after the login key is sent (Cnet_SendConnPair).
   Games: File 2 only.
   Versions: Japanese. */
void func_00557670(void) {
    SetSendCommand(send_work, LOBBY_CMD_61A0);
    SetSendData8(send_work, D_00638E42[0]);
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
}

/* File 2's reader for the answer to command 0x61A0, during the login. While the login job runs (burst job 0) and the
   answer has no error, it keeps the answer's two 4-byte numbers and passes the login job's function news 12
   (CallBack_Event_Login turns them, as seconds, into the two time limits it keeps in frames: seconds times 30). With an
   error it keeps the server's message and raises event 2, so the lobby shows it. When no login runs it does nothing.
   Runs when that message arrives (the lobby's table of message readers calls it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Notice_Read(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        if (CnetSys_w.rres == 0) {
            GetRecvData32(f2_D_00671A24, GetRecvData32(f2_D_00671A20, recv_work));
            res.val = 0;
            res.id = 0xC;
            CnetSys_w.burst[0].cb(res, &res);
            return;
        }
        __cnet_Recv_ServerMessage();
        _cnetEvent_JumpCallBack(2, 0);
    }
}

/* Gives the first number of the answer to command 0x61A0: a time limit in seconds, which the login's news reader
   (CallBack_Event_Login) turns into frames.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ServerNotice_GetFirst(s32 *out) {
    *out = D_00671A20[0];
}

/* Gives the second number of the answer to command 0x61A0: a second time limit in seconds, which the login's news
   reader (CallBack_Event_Login) turns into frames.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ServerNotice_GetSecond(s32 *out) {
    *out = D_00671A24[0];
}

/* File 2's reader for the server's command 0x6003 (the server closes the session): keeps the server's message and
   raises event 2, so the lobby shows the message (flag_server_notice_1 hears it). Runs when that message arrives (the
   lobby's table of message readers calls it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lbs_RecvServerMsg(void) {
    __cnet_Recv_ServerMessage();
    _cnetEvent_JumpCallBack(2, 0);
}

/* Writes the result byte of a message being built (byte 0xC of its work, the header's result). File 2's
   Lbs_AnswerMatchRecord calls it, under the name SetSendResult, to answer 0xFF when there is no record to send.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Request_SetResult(void *request, s8 result) {
    FIELD(request, s8, 0xC) = result;
}

/* File 2's reader for the answer with the number of plazas (command 0x6203; Capcom's code calls a plaza, lobby or room
   a "piece"). When there is no error it reads the count (D_0063C54C), then passes the result back to the code that
   asked. Runs when that message arrives (the lobby's table of message readers calls it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reply_ReadPieceCount(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_NumOfPiece(D_0063C54C);
    }
    _cnet_Return_CallBack(0);
}

/* Cnet_GetPlazaName: Cnet_ stands for lobby client.
   Copies the name of plaza number room (plazas are numbered from 1) from the plaza table into dst, for the plaza list
   to draw. Each entry of the table is 0x164 bytes (356) and holds the name 0x1E bytes in (0x48BE is that place for the
   first plaza). Always gives back 0. Runs when the plaza list's answer comes (PlazaList_TakeAnswer).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetPlazaName(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x48BE);
    return 0;
}

/* Cnet_GetPlazaPlayerCounts: Cnet_ stands for lobby client.
   Copies the first n player counts of plaza number room into out, for the room list. Unlike its neighbours it does not
   take 1 off the number: its starting place is one table entry earlier, so it reads the same entry. Always gives back
   0. Runs when the plaza list's player counts come (PlazaList_ReadPlayerCounts).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetPlazaPlayerCounts(u16 room, u16 n, u16 *out) {
    s32 i;

    for (i = 0; i < n; i++) {
        out[i] = ((TwinRoomList *)((u8 *)&CnetSys_w + room * 0x164))->list[i];
    }
    return 0;
}

/* Cnet_GetPlazaExplanation: Cnet_ stands for lobby client.
   Copies the description of plaza number room (the line under its name; 0x62 bytes into the plaza's table entry, 0x4902
   for the first) into dst, for the plaza list. Always gives back 0. Runs when the plaza list's answer comes
   (PlazaList_TakeAnswer).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetPlazaExplanation(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x4902);
    return 0;
}

/* Gives the number of lobbies the server sent (the lobby count of the lobby client's notes), for the lobby list. Always
   gives back 0. Runs when the lobby list's answers come (LobbyList_TakeAnswer).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Lbs_GetLobbyCount(u16 *out) {
    *out = D_0064FF3E[0];
    return 0;
}

/* Copies the name of lobby number room (lobbies are numbered from 1) from the lobby table into dst, for the lobby list
   (0x1E bytes into the lobby's 0x164-byte entry; 0x56A6 for the first). Always gives back 0. Runs when the lobby list's
   answer comes (LobbyList_TakeAnswer).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetLobbyName(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x56A6);
    return 0;
}

/* Gives a lobby's status byte (what its values stand for is not known yet), by the lobby's number, for the lobby list.
   Unlike the other lobby getters it does not take 1 off the number first. Always gives back 0. Runs when the lobby
   list's answers come.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetLobbyStatus(s32 room, u8 *out) {
    *out = *(D_006500CE + ((room & 0xFFFF) * CNET_ROOM_SIZE));
    return 0;
}

/* Copies the description of lobby number room (0x62 bytes into its table entry; 0x56EA for the first) into dst, for the
   lobby list. Always gives back 0. Runs when the lobby list's texts come (LobbyList_TakeAnswerTexts).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetLobbyExplanation(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x56EA);
    return 0;
}

/* File 2's reader for the answer with the number of rooms (command 0x6401), despite its name: when there is no error it
   reads the count into the room count of the lobby client's notes (D_0064FF40, where Cnet_GetRoomCount reads it), then
   passes the result back to the code that asked. Runs when that message arrives (the lobby's table of message readers
   calls it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Cnet_RecvLobbyCount(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_NumOfPiece(D_0064FF40);
    }
    _cnet_Return_CallBack(0);
}

/* File 2's reader for the answer to "may a room's name be changed?" (command 0x6601): when there is no error it keeps
   the answer's one byte (D_00654904), then passes the result back to the code that asked. File 1's twin is
   _cnet_RecvFromLbs_AnswerRoomNamePermission. Runs when that message arrives (the lobby's table of message readers
   calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_0055B2B0(void) {
    u8 value;

    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(&value);
        D_00654904[0] = value;
    }
    _cnet_Return_CallBack(0);
}

/* File 2's reader for the answer to "may a room's password be set?" (command 0x6602): as func_0055B2B0, keeping the
   byte in D_00654905. File 1's twin is _cnet_RecvFromLbs_AnswerRoomPasswordPermission. Runs when that message arrives
   (the lobby's table of message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_0055B3E0(void) {
    u8 value;

    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(&value);
        D_00654905[0] = value;
    }
    _cnet_Return_CallBack(0);
}

/* File 2's reader for the answer to "how many rules does a room have?" (command 0x6603): as func_0055B2B0, keeping the
   count in D_00654906. Runs when that message arrives (the lobby's table of message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_0055BDF0(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(D_00654906);
    }
    _cnet_Return_CallBack(0);
}

/* Does nothing: File 2's reader for the server's command 0x6609 (the answer to setting a room's name; the room setup
   job does not wait for it), which File 2 takes no action on. Runs when that message arrives (the lobby's table of
   message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_0055C220(void) {
}

/* Does nothing: File 2's reader for the server's command 0x660B (the answer to setting one of a room's rules; the room
   setup job does not wait for it), which File 2 takes no action on. Runs when that message arrives (the lobby's table
   of message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_0055C230(void) {
}

/* Reads an id (a 2-byte number: the plaza's, lobby's or room's number) and then n 2-byte numbers (its player counts)
   from the server's message, into id and vals. Runs when a plaza's, lobby's or room's player counts arrive (the
   _cnet_RecvFromLbs_Both...JoinUser readers).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reply_ReadIdAndValues(u16 n, u16 *id, u16 *vals) {
    int r = GetRecvData16(id, recv_work);
    s32 i;

    for (i = 0; i < n; i++) {
        r = GetRecvData16(vals, r);
        vals++;
    }
}

/* Gives where the player searched for is: the plaza (cls), lobby (area) and room (floor) numbers and a kind byte (what
   its values stand for is not known yet). Runs when the user search's answer is shown (UserSearch_TakeAnswer).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_GetPlace(u16 *cls, u16 *area, u16 *floor, u8 *kind) {
    *cls = D_0067E498[0];
    *area = D_0067E49A[0];
    *floor = D_0067E49C[0];
    *kind = D_0067E49F[0];
}

/* Starts a search for a player by their id (arg0) as a waiting request; arg1 is the function that hears the server's
   answer. Gives back the number of the waiting request, or -1 when all 128 are in use. Runs when the mail screens check
   a friend (FriendCheck_Run).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
int UserSearch_Send(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = UserSearch_RequestByIdF2(arg0);
        return slot;
    }
    return -1;
}

/* Gives where the player searched for is, as UserSearch_GetPlace does: the two are the same code under two names, one
   for each screen that reads it (this one UserSearch_TakeResults). The kind byte's values are not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_CopyPlace(u16 *cls, u16 *area, u16 *floor, u8 *kind) {
    *cls = D_0067E498[0];
    *area = D_0067E49A[0];
    *floor = D_0067E49C[0];
    *kind = D_0067E49F[0];
}

/* Reads where a searched-for player is from the server's answer: the plaza, lobby and room numbers (2-byte numbers) and
   the kind byte. Runs when the user search's answer arrives (UserSearch_TakeAnswerF2).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_ReadPlace(void) {
    GetRecvData8(D_0067E49F,
                 GetRecvData16(D_0067E49C, GetRecvData16(D_0067E49A, GetRecvData16(D_0067E498, recv_work))));
}

/* File 2's reader for one part of a patch (command 0x6122; an update to the game's online code that the server sends at
   login): adds it to the download while the login job runs (D_0064C4E8, burst job 0's running mark). Runs when that
   message arrives (the lobby's table of message readers calls it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Patch_Recv(void) {
    if (D_0064C4E8[0] != 0) {
        __cnet_Recv_PatchData();
    }
}

/* Does nothing: File 2's reader for the server's command 0x6123 (the end of a patch; the patch is checked when the
   server says it is complete), which File 2 takes no action on. Runs when that message arrives (the lobby's table of
   message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_005607A0(void) {
}

/* Does nothing: File 2's reader for the server's command 0x6110 (the version of the service's terms), which File 2
   takes no action on. Runs when that message arrives (the lobby's table of message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_00560960(void) {
}

/* Does nothing: File 2's reader for the server's command 0x6111 (where the service's terms can be read), which File 2
   takes no action on. Runs when that message arrives (the lobby's table of message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_00560970(void) {
}

/* File 2's reader for the answer to a lobby web page request (command 0x6801): calls code outside this program
   (func_703A40, in the network library; what it does is not known yet). Runs when that message arrives (the lobby's
   table of message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_00560980(void) {
    func_703A40();
}

/* Does nothing: File 2's reader for the server's command 0x6112 (the answer to agreeing to the service's terms), which
   File 2 takes no action on. Runs when that message arrives (the lobby's table of message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_00560990(void) {
}

/* Sends your typed chat line: the chat line (chat_line_f2.c) calls it with where to send (kind), the text and its
   length in bytes, which go on unchanged to __cnet_SendSet_ChatMessage. Runs when the player sends a chat line. File
   1's twin is cnLBS_Send_ChatMessage.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Chat_Send(int kind, int text, int len) {
    __cnet_SendSet_ChatMessage(kind, text, len);
}

/* File 2's reader for a data message from another player (command 0x6708; a chat message that carries data, not text):
   reads the sender's 8-byte id (into D_006850D0) and up to 0x300 bytes (768) of data (into D_0066BE14), then raises
   event 0xC (ChatBinary_OnReceive reads it). File 1's twin is _cnet_RecvFromLbs_NoticeChatBinary. Runs when that
   message arrives (the lobby's table of message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_00560B80(void) {
    GetRecvDataOption3(D_0066BE14, 0x300, GetRecvDataOption3(D_006850D0, 8, recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

/* File 2's reader for command 0x670E, the second kind of data message: the same code as func_00560B80 (sender's id and
   data, then event 0xC). Runs when that message arrives (the lobby's table of message readers calls it).
   Games: File 2 only.
   Versions: Japanese. */
void func_00560DE0(void) {
    GetRecvDataOption3(D_0066BE14, 0x300, GetRecvDataOption3(D_006850D0, 8, recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

/* Does nothing: the fourth step (after start, run and quit) of each of File 2's web browser modes: the normal browser,
   the page poster and the page reader (their step tables in lobby_ptr_tables_f2.c). File 1 has BsRetValOnly in that
   place.
   Games: File 2 only.
   Versions: Japanese. */
void func_00561B20(void) {
}

/* File 2's reader for a text from the server (command 0x6010): keeps the server's message, then raises event 0x2B when
   it is news (File 2's PlazaSettings_TakeChanged hears it) or passes the result back when it is an answer. Runs when
   that message arrives (the lobby's table of message readers calls it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lbs_RecvServerMsgCb(void) {
    __cnet_Recv_ServerMessage();
    _cnet_Return_CallBack(0x2B);
}
