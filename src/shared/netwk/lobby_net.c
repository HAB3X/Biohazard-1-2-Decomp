/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_net.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gLobbyRecvHdr recv_header
#define gNetHandlers pFunc
#define LobbyMsg_RecvU16 __cnet_Recv_Word
#define LobbyMsg_GetBlob GetRecvDataOption3
#define LobbyMsg_GetBytes GetRecvDataOption
#define LobbyMsg_GetString GetRecvDataString
#define LobbyMsg_GetU16 GetRecvData16
#define LobbyMsg_GetU32 GetRecvData32
#define LobbyMsg_GetU8 GetRecvData8
#define LobbyNotify_DepartCancel _cnet_RecvFromLbs_NoticeAnnexLeaver
#define LobbyPkt_Begin Mcs_SetSendCommand
#define LobbyPkt_BeginCmd SetSendCommand
#define LobbyPkt_End SetSendCommandLen
#define LobbyPkt_Keepalive __cnet_SendSet_LineCheck
#define LobbyPkt_LobbyLeave __cnet_SendSet_Logout
#define LobbyPkt_Logout __cnet_SendSet_ShutDown
#define LobbyPkt_PutBytes SetSendStringData
#define LobbyPkt_PutU16 SetSendData16
#define LobbyPkt_PutU32 SetSendData32
#define LobbyPkt_PutU8 SetSendData8
#define LobbyPkt_Send Write_Socket
#define LobbyPkt_SetError SetSendResult
#define LobbySrvReq_Keepalive _cnet_RecvFromLbs_RequestLineCheck
#define Lobby_RouteMessage _sub_InOutRoomMember
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define NetReq_ClearAll cnLBS_Init_LobbyBgProcess
#define NetReq_CountFree __cnetSub_Get_RestBgWork
#define Net_CallHandler _cnetEvent_JumpCallBack
#define Net_SetHandler cnLBS_Set_CallBackNoticeEvent
#define gLobbyNet CnetSys_w
#define gLobbyPkt send_work
#define gLobbyRecvData recv_work

#include "mh2/lobby_net.h"
#include "mh2/nethttp.h"
#include "mh2/lobby_connect.h"

extern void (*gLobbyCmdHandler[])(void);
extern void (*gNetHandlers[])(NetMsg m, NetMsg *pm);
extern struct {
    u16 seq;
} gLobbyCmdSeq;

extern LobbyNet gLobbyNet;
extern u8 gLobbyCmdHi[];
extern u8 gLobbyCmdLo[];
extern u8 gLobbyCmdKind[];
extern u8 gLobbyCmdFlag[];
extern LobbyHdr gLobbyRecvHdr;
char *strcpy(void *dst, const void *src);


/* Registers the handler of a route: Lobby_RouteMessage(route) calls it. */
// src: MH2 0x00718470
// src: MH1 0x005AD140
void Net_SetHandler(s32 route, void (*handler)(NetMsg, NetMsg *)) {
    gNetHandlers[route] = handler;
}


/*
 * Calls the handler of a route (if one is registered) with a message of
 * kind 1 whose flag is the route.
 */
// src: MH2 0x00718490
// src: MH1 0x005AD160
void Net_CallHandler(s32 route, s32 unused) {
    NetMsg msg;

    msg.flag = route;
    msg.kind = 1;
    if (gNetHandlers[(u16)route] != NULL) {
        gNetHandlers[(u16)route](msg, NULL);
    }
}

void Lobby_RouteMessage(s32 route);


/* Frees every request slot. */
// src: MH2 0x00718570
// src: MH1 0x005AD240
void NetReq_ClearAll(void) {
    memset(gLobbyNet.req, 0, sizeof(gLobbyNet.req));
}

void NetTask_ClearAll(void);


/*
 * Takes a free request slot for a request about to be sent, with the
 * callbacks of its reply; returns the slot, -1 if none is free.
 */
// src: MH2 0x007185B0
// src: MH1 0x005AD280
s32 NetReq_Alloc(u8 state, void (*onTick)(s32), void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    for (i = 0; i < NET_REQ_COUNT; i++) {
        if (gLobbyNet.req[i].state == NET_REQ_FREE) {
            gLobbyNet.req[i].state = state;
            gLobbyNet.req[i].unk19 = 0;
            gLobbyNet.req[i].onReply = onReply;
            gLobbyNet.req[i].onTick = onTick;
            return i;
        }
    }
    return -1;
}

s32 NetReq_TakeFixed(s32 i, void (*onTick)(s32), void (*onReply)(NetMsg, NetMsg *));

s32 NetReq_OnReply(NetMsg msg, s32 unusedA, s32 unusedB);

void Net_TickRequests(void);


/* the number of free request slots */
// src: MH2 0x00718860
// src: MH1 0x005AD500
s32 NetReq_CountFree(void) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < NET_REQ_COUNT; i++) {
        if (gLobbyNet.req[i].state == NET_REQ_FREE) {
            n++;
        }
    }
    return n;
}

s32 NetReq_FindReply(void);

s32 Lobby_DispatchCommand(u16 cmd, s32 kind, u8 flag);

s32 Lobby_ReceiveAll(s32 sock);

void Lobby_HandleMessage(void);

s32 LobbyReq_LobbyLeave(void (*onReply)(NetMsg, NetMsg *));


/* Sends 6002 (no payload); returns its sequence number. */
// src: MH2 0x00718C00
// src: MH1 0x005AD850
s32 LobbyPkt_LobbyLeave(void) {
    s32 seq;

    seq = LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_LOBBY_LEAVE);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
    return seq;
}

void LobbyReply_LobbyLeave(void);

s32 LobbyReq_Logout(void (*onReply)(NetMsg, NetMsg *));


/* Sends 6006 (no payload); returns its sequence number. */
// src: MH2 0x00718D20
// src: MH1 0x005AD970
s32 LobbyPkt_Logout(void) {
    s32 seq;

    seq = LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_LOGOUT);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
    return seq;
}

void LobbyReply_Logout(void);

s32 LobbyNet_GetErrText(char *dst);


/*
 * The server's keep-alive request (6001): answers it and notes the answer sent.
 */
// src: MH2 0x00718E00
// src: MH1 0x005ADA50
void LobbySrvReq_Keepalive(void) {
    LobbyPkt_Keepalive();
    gLobbyNet.sentKeepalive = 1;
}


/* Sends the keep-alive's answer (6001, no payload). */
// src: MH2 0x00718E30
// src: MH1 0x005ADA80
void LobbyPkt_Keepalive(void) {
    LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_KEEPALIVE_ANSWER);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
}

void LobbyNotify_ServerClose(void);


/* The departure for a quest is cancelled (6004). */
// src: MH2 0x00718EA0
// src: MH1 0x005A9520
void LobbyNotify_DepartCancel(void) {
    Lobby_RouteMessage(NET_ROUTE_DEPART_CANCEL);
}

void LobbyNotify_DepartError(void);

void LobbyNotify_ServerLeave(void);


/* Reads a byte of a message; returns the next field. */
// src: MH2 0x00718F10
// src: MH1 0x005ADB60
u8 *LobbyMsg_GetU8(void *dst, u8 *src) {
    *(u8 *)dst = *src;
    return src + 1;
}


/* Reads a big-endian u16 of a message; returns the next field. */
// src: MH2 0x00718F20
// src: MH1 0x005ADB70
u8 *LobbyMsg_GetU16(void *dst, u8 *src) {
    ((u8 *)dst)[1] = src[0];
    ((u8 *)dst)[0] = src[1];
    return src + 2;
}


/* Reads a big-endian u32 of a message; returns the next field. */
// src: MH2 0x00718F40
// src: MH1 0x005ADB90
u8 *LobbyMsg_GetU32(void *dst, u8 *src) {
    ((u8 *)dst)[3] = src[0];
    ((u8 *)dst)[2] = src[1];
    ((u8 *)dst)[1] = src[2];
    ((u8 *)dst)[0] = src[3];
    return src + 4;
}


/*
 * Reads a string (a big-endian u16 length, then the characters) and ends it
 * with a 0; returns the next field.
 */
// src: MH2 0x00718F70
// src: MH1 0x005ADBC0
u8 *LobbyMsg_GetString(void *dst, u8 *src) {
    u16 n;

    n = (u16)(src[0] << 8) | src[1];
    memcpy(dst, src + 2, n);
    ((u8 *)dst)[n] = 0;
    return src + (n + 2);
}


/* Reads n bytes; returns the next field. */
// src: MH2 0x00718FE0
// src: MH1 0x005ADC30
u8 *LobbyMsg_GetBytes(void *dst, u8 *src, u16 n) {
    memcpy(dst, src, n);
    return src + n;
}


/* a blob: a big-endian length, then the bytes, of which at most max are kept */
// src: MH2 0x00719020
// src: MH1 0x005ADC70
u8 *LobbyMsg_GetBlob(void *dst, u16 max, u8 *src) {
    u16 n;
    s32 copy;

    n = (u16)(src[0] << 8) | src[1];
    copy = n;
    if (max < n) {
        copy = max;
    }
    if (copy != 0) {
        memcpy(dst, src + 2, (u16)copy);
    }
    return src + (n + 2);
}

void LobbyMsg_ReadErrText(void);

u8 *LobbyMsg_ReadU8(void *dst);


/* Reads the first field of the message received, a u16. */
// src: MH2 0x007190E0
// src: MH1-SYM lobby 0x005ADD30
u8 *LobbyMsg_RecvU16(void *dst) {
    return LobbyMsg_GetU16(dst, gLobbyRecvData);
}

u8 *LobbyMsg_ReadU32(void *dst);

u8 *LobbyMsg_ReadU8Str(void *first, void *second);

u8 *LobbyMsg_ReadU8U8(void *first, void *second);

u8 *LobbyMsg_ReadU16U8(void *first, void *second);

u8 *LobbyMsg_ReadU16U16(void *first, void *second);

u8 *LobbyMsg_ReadU16U32(void *first, void *second);


/* Reads the message received as two bytes and a string. */
// src: MH2 0x00719240
u8 *LobbyMsg_ReadU8U8Str(void *first, void *second, void *third) {
    return LobbyMsg_GetString(third, LobbyMsg_GetU8(second, LobbyMsg_GetU8(first, gLobbyRecvData)));
}

u16 LobbyPkt_BeginCmd(LobbyPkt *pkt, u16 entry);


/* starts a message (magic LOBBY_MAGIC_RAW) with a raw code, echoing the message received */
// src: MH2 0x007193A0
// src: MH1 0x005ADFE0
void LobbyPkt_Begin(LobbyPkt *pkt, u16 rawCode) {
    s32 code;

    memset(pkt->data, 0, sizeof(pkt->data));
    code = rawCode;
    pkt->cmd[0] = code >> 8;
    pkt->cmd[1] = code;
    pkt->len = 0;
    pkt->pos = 0;
    pkt->magic = LOBBY_MAGIC_RAW;
    pkt->ff[0] = 255;
    pkt->ff[1] = 255;
    pkt->ff[2] = 255;
    pkt->flag = 0;
    pkt->err = 0;
    memcpy(pkt->echo, gLobbyRecvHdr.echo, 2);
}

void LobbyPkt_SetFlag(LobbyPkt *pkt, u8 flag);


/* Sets a reply's error byte: 255 refuses the server's request. */
// src: MH2 0x00719440
// src: MH1 0x005AE080
void LobbyPkt_SetError(LobbyPkt *pkt, u8 err) {
    pkt->err = err;
}


/* closes the message: the payload size into the header */
// src: MH2 0x00719450
// src: MH1 0x005AE090
void LobbyPkt_End(LobbyPkt *pkt) {
    pkt->size[0] = pkt->pos >> 8;
    pkt->size[1] = pkt->pos;
}


/* Appends a byte to the payload. */
// src: MH2 0x00719470
// src: MH1 0x005AE0B0
void LobbyPkt_PutU8(LobbyPkt *pkt, u8 value) {
    /* pkt->data[pkt->pos], written as an offset from the packet's start:
     * the compiler then adds the two in the game's order */
    *((u8 *)pkt + pkt->pos + 16) = value;
    pkt->len++;
    pkt->pos++;
}


/* Appends a big-endian u16 to the payload. */
// src: MH2 0x007194A0
// src: MH1 0x005AE0E0
void LobbyPkt_PutU16(LobbyPkt *pkt, u16 value) {
    s32 wide = value;
    u8 *dst = &pkt->data[pkt->pos];

    dst[0] = wide >> 8;
    dst[1] = wide;
    pkt->len += 2;
    pkt->pos += 2;
}


/* Appends a big-endian u32 to the payload. */
// src: MH2 0x007194E0
// src: MH1 0x005AE120
void LobbyPkt_PutU32(LobbyPkt *pkt, u32 value) {
    u8 *dst = &pkt->data[pkt->pos];

    dst[0] = value >> 24;
    dst[1] = value >> 16;
    dst[2] = value >> 8;
    dst[3] = value;
    pkt->len += 4;
    pkt->pos += 4;
}


/* Appends n bytes to the payload as they are. */
// src: MH2 0x00719520
// src: MH1 0x005AE160
void LobbyPkt_PutBytes(LobbyPkt *pkt, void *src, u16 n) {
    memcpy(&pkt->data[pkt->pos], src, n);
    pkt->len += n;
    pkt->pos += n;
}

void LobbyPkt_PutBlob(LobbyPkt *pkt, void *src, u16 n);

void LobbyPkt_PutBlob2(LobbyPkt *pkt, void *src, u16 n);

void LobbyPkt_PutBytes2(LobbyPkt *pkt, void *src, u16 n);

s32 LobbyPkt_Send(LobbyPkt *pkt);

extern u8 gLobbyCmdHi[LOBBY_CMD_COUNT];
extern u8 gLobbyCmdLo[LOBBY_CMD_COUNT];
extern u8 gLobbyCmdKind[LOBBY_CMD_COUNT];
extern u8 gLobbyCmdFlag[LOBBY_CMD_COUNT];
extern void (*gLobbyCmdHandler[LOBBY_CMD_COUNT])(void);
