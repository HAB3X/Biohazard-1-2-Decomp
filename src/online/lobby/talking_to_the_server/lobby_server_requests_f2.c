/* FILE 2 ONLY | online > lobby > talking to the server > lobby_server_requests_f2.c */
/* NETWK.BIN, File 2 (NETWK.BIN is the online part of the game, loaded when you go online): requests to the lobby server
   and the reading of its answers. The lobby server is Capcom's computer that holds the plazas, lobbies and rooms you
   meet other players in. Most functions here are handlers: the lobby server's message table (lobby_ptr_tables_f2.c)
   runs one when a message of its kind arrives, and it reads the message's numbers and texts in order
   (GetRecvData8/16/32 read a 1-, 2- or 4-byte number; each answers where the next one starts). Also the names and
   explanations of plazas and lobbies, the player records, the user search, chat, server notices and the download list.
   D_0064C69C holds the answer's error (0 for none).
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

/* Takes the files the server sent: when the download worked (res.val 0) it copies the download list's rows into
   gDownloadFiles and each file's bytes into one work area (0x2100 bytes, cleared first; each file starts on a 64-byte
   boundary), keeps where each file starts, and moves the front end's steps on. A failure (-1) only moves the steps on.
   It does nothing while the front end is in mode 6. Runs when the server's download answer comes. Name: worked out from
   what it does.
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

/* Copies the number of players in the annex (a lobby's extra area) into gAnnexPlayerCount for the online front end.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void copy_lobby_halfword(void) {
    Cnet_GetAnnexPlayerCount(gAnnexPlayerCount);
}

/* Runs when the server sends its connection pair (two numbers that pair this console with the server): reads it, sends
   it back, then sends the next command (func_00557670). Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Cnet_SendConnPair(void) {
    GetRecvData16(D_0064C69E, recv_work);
    __cnet_SendSet_ConnectionPair();
    func_00557670();
}

/* Cnet_TakeEcho: Cnet_ stands for lobby client.
   Runs when the server's echo comes back while you log in: adds the echo's time (sixteen times D_0064C6DC, in the
   server's ticks) to a total and sends another echo, four in all. After the fourth it keeps the average of the four
   (D_00638E5C) as the line's delay and sends the first data. Name: worked out from what it does (as Monster Hunter's
   network library does).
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
   Does nothing: the server's answer about the bill estimate (the price of play time) is ignored. Name: from the game's
   symbols (Monster Hunter 1's symbol table: the same handler list, its entries in the same order).
   Games: File 2 only.
   Versions: Japanese. */
void _cnet_RecvFromLbs_AnswerBillEstimate(void) {
}

/* Runs when the server asks for it: sends the telephone number (cnet: Capcom's lobby client). Name: worked out from
   what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Cnet_SendPhone(void) {
    __cnet_SendSet_TelephoneNumber();
}

/* Does nothing: an empty place in the lobby server's message table.
   Games: File 2 only.
   Versions: Japanese. */
void func_005565B0(void) {
}

/* Runs when the server asks (request 0x6138) for the record of the last match: sends it, while one is kept
   (D_0064C4E8). Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lbs_SendMatchRecord(void) {
    if (D_0064C4E8[0] != 0) {
        Lbs_AnswerMatchRecord();
    }
}

/* Reads one entry of a player's record (the numbers the records pages show) when the server sends it, while the record
   request waits (D_0064C608). The entry goes in File 2's record table (3 columns, 0x118 bytes each). When D_0064C69A is
   above 0x27 it also reads two groups of three users (each two bytes, an 8-byte id and a 16-byte handle). Every message
   counts one more entry read. The shared copy is _cnet_RecvFromLbs_AnswerPersonalRecordData in cnlbsg.c. Name: worked
   out from what it does.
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

/* Reads the text and six bytes of one entry of a player's record when the server sends them, while the record request
   waits, and counts one more entry read. The shared copy is _cnet_RecvFromLbs_AnswerPersonalRecordVide in cnlbsg.c.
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

/* Sends the lobby server command 0x61A0 with one byte (D_00638E42) after the connection pair.
   Games: File 2 only.
   Versions: Japanese. */
void func_00557670(void) {
    SetSendCommand(send_work, LOBBY_CMD_61A0);
    SetSendData8(send_work, D_00638E42[0]);
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
}

/* Runs when a server notice comes: while a request waits for it (burst slot 0) and no error is set, it keeps the
   notice's two numbers and tells the request (answer 0, kind 0xC). Otherwise it shows the server's message and signals
   event 2. Name: worked out from what it does.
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

/* Gives the first number of the last server notice. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ServerNotice_GetFirst(s32 *out) {
    *out = D_00671A20[0];
}

/* Gives the second number of the last server notice. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ServerNotice_GetSecond(s32 *out) {
    *out = D_00671A24[0];
}

/* Runs when the server sends a message to show: reads it and signals event 2. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lbs_RecvServerMsg(void) {
    __cnet_Recv_ServerMessage();
    _cnetEvent_JumpCallBack(2, 0);
}

/* Writes a send request's result (byte 0xC of the request). Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Request_SetResult(void *request, s8 result) {
    FIELD(request, s8, 0xC) = result;
}

/* Runs when an answer in pieces starts: reads how many pieces will follow (when there is no error), then lets the
   waiting request go on. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reply_ReadPieceCount(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_NumOfPiece(D_0063C54C);
    }
    _cnet_Return_CallBack(0);
}

/* Cnet_GetPlazaName: Cnet_ stands for lobby client.
   Copies plaza room's name (plazas are numbered from 1) into dst; the plaza list draws it. Answers 0. Name: worked out
   from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetPlazaName(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x48BE);
    return 0;
}

/* Cnet_GetPlazaPlayerCounts: Cnet_ stands for lobby client.
   Copies the first n player counts of plaza room's list into out, for the room list. Answers 0. Name: worked out from
   what it does.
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
   Copies plaza room's explanation (the line under its name) into dst, for the plaza list. Answers 0. Name: worked out
   from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetPlazaExplanation(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x4902);
    return 0;
}

/* Gives the number of lobbies the server sent, for the lobby list. Answers 0. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Lbs_GetLobbyCount(u16 *out) {
    *out = D_0064FF3E[0];
    return 0;
}

/* Copies lobby room's name (lobbies are numbered from 1) into dst, for the lobby list. Answers 0. Name: worked out from
   what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetLobbyName(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x56A6);
    return 0;
}

/* Gives lobby room's status byte, for the lobby list. Answers 0. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetLobbyStatus(s32 room, u8 *out) {
    *out = *(D_006500CE + ((room & 0xFFFF) * CNET_ROOM_SIZE));
    return 0;
}

/* Copies lobby room's explanation into dst, for the lobby list. Answers 0. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetLobbyExplanation(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x56EA);
    return 0;
}

/* Runs when the lobby list's answer starts: reads how many lobbies follow (when there is no error), then lets the
   waiting request go on. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Cnet_RecvLobbyCount(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_NumOfPiece(D_0064FF40);
    }
    _cnet_Return_CallBack(0);
}

/* Runs when its server answer comes: reads one setting byte into D_00654904 (when there is no error), then lets the
   waiting request go on.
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

/* As func_0055B2B0, for the setting byte D_00654905.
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

/* As func_0055B2B0, for the setting byte D_00654906.
   Games: File 2 only.
   Versions: Japanese. */
void func_0055BDF0(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(D_00654906);
    }
    _cnet_Return_CallBack(0);
}

/* Does nothing: an empty place in the lobby server's message table.
   Games: File 2 only.
   Versions: Japanese. */
void func_0055C220(void) {
}

/* Does nothing: an empty place in the lobby server's message table.
   Games: File 2 only.
   Versions: Japanese. */
void func_0055C230(void) {
}

/* Reads an id and then n 2-byte numbers from the server's message. Name: worked out from what it does.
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

/* Gives where the user you searched for is: the plaza, lobby and room numbers and a kind byte. Name: worked out from
   what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_GetPlace(u16 *cls, u16 *area, u16 *floor, u8 *kind) {
    *cls = D_0067E498[0];
    *area = D_0067E49A[0];
    *floor = D_0067E49C[0];
    *kind = D_0067E49F[0];
}

/* Starts a search for a user (by id arg0) in the background (a request slot; arg1 is passed to the slot). The mail
   screens call it. Answers the slot, or -1 when none is free. Name: worked out from what it does.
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

/* Gives where the user you searched for is, as UserSearch_GetPlace does (the two are the same code). Name: worked out
   from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_CopyPlace(u16 *cls, u16 *area, u16 *floor, u8 *kind) {
    *cls = D_0067E498[0];
    *area = D_0067E49A[0];
    *floor = D_0067E49C[0];
    *kind = D_0067E49F[0];
}

/* Reads where a searched-for user is from the server's answer: the plaza, lobby and room numbers and the kind byte.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_ReadPlace(void) {
    GetRecvData8(D_0067E49F,
                 GetRecvData16(D_0067E49C, GetRecvData16(D_0067E49A, GetRecvData16(D_0067E498, recv_work))));
}

/* Runs when part of a patch (an update the server sends) arrives: reads it while a patch is expected (D_0064C4E8).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Patch_Recv(void) {
    if (D_0064C4E8[0] != 0) {
        __cnet_Recv_PatchData();
    }
}

/* Does nothing: an empty place in the lobby server's message table.
   Games: File 2 only.
   Versions: Japanese. */
void func_005607A0(void) {
}

/* Does nothing: an empty place in the lobby server's message table.
   Games: File 2 only.
   Versions: Japanese. */
void func_00560960(void) {
}

/* Does nothing: an empty place in the lobby server's message table.
   Games: File 2 only.
   Versions: Japanese. */
void func_00560970(void) {
}

/* Runs when its server message comes: calls func_703A40 in the network library (what it does is not known yet).
   Games: File 2 only.
   Versions: Japanese. */
void func_00560980(void) {
    func_703A40();
}

/* Does nothing: an empty place in the lobby server's message table.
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

/* Runs when its server notice comes: reads an 8-byte part and a text of up to 0x300 bytes, then signals event 0xC (a
   notice has come).
   Games: File 2 only.
   Versions: Japanese. */
void func_00560B80(void) {
    GetRecvDataOption3(D_0066BE14, 0x300, GetRecvDataOption3(D_006850D0, 8, recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

/* As func_00560B80, for the second kind of notice in the table (the same code).
   Games: File 2 only.
   Versions: Japanese. */
void func_00560DE0(void) {
    GetRecvDataOption3(D_0066BE14, 0x300, GetRecvDataOption3(D_006850D0, 8, recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

/* Does nothing: an empty place in the lobby server's message table.
   Games: File 2 only.
   Versions: Japanese. */
void func_00561B20(void) {
}

/* Runs when the server sends a message to show while a request waits: reads it and lets the request go on with answer
   0x2B. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lbs_RecvServerMsgCb(void) {
    __cnet_Recv_ServerMessage();
    _cnet_Return_CallBack(0x2B);
}
