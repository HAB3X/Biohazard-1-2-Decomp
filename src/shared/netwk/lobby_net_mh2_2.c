/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_net.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gLobbyRecvHdr recv_header
/* MH2's LobbyNet is Outbreak's CnetSys_w (CnetSys_w, include/online/cnet_f1.h) with 0x290 more bytes of request
   slots in front: the fields used here (MH2 0x1274-0x127C) are CnetSys_w's rcmd..rres (0xFE4-0xFEC). */
#define gLobbyNet D_0064B420
#define gLobbyRecvHdr recv_header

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

void Net_SetHandler(s32 route, void (*handler)(NetMsg, NetMsg *));

void Net_CallHandler(s32 route, s32 unused);

void Lobby_RouteMessage(s32 route);

void NetReq_ClearAll(void);

void NetTask_ClearAll(void);

s32 NetReq_Alloc(u8 state, void (*onTick)(s32), void (*onReply)(NetMsg, NetMsg *));

s32 NetReq_TakeFixed(s32 i, void (*onTick)(s32), void (*onReply)(NetMsg, NetMsg *));

s32 NetReq_OnReply(NetMsg msg, s32 unusedA, s32 unusedB);

void Net_TickRequests(void);

s32 NetReq_CountFree(void);

s32 NetReq_FindReply(void);

s32 Lobby_DispatchCommand(u16 cmd, s32 kind, u8 flag);

s32 Lobby_ReceiveAll(s32 sock);


/* unpacks the header received (kind << 4, flag, cmd, size, echo, error) and
 * calls the command's handler */
// src: MH2 0x00718AB0
void Lobby_HandleMessage(void) {
    u16 cmd;

    gLobbyNet.flag = gLobbyRecvHdr.flag;
    cmd = gLobbyRecvHdr.cmd[0] << 8;
    cmd |= gLobbyRecvHdr.cmd[1];
    gLobbyNet.replyErr = gLobbyRecvHdr.err;
    gLobbyNet.cmd = cmd;
    gLobbyNet.echo = gLobbyRecvHdr.echo[0] << 8;
    gLobbyNet.echo |= gLobbyRecvHdr.echo[1];
    gLobbyNet.size = gLobbyRecvHdr.size[0] << 8;
    gLobbyNet.size |= gLobbyRecvHdr.size[1];
    if (Lobby_DispatchCommand(cmd, gLobbyRecvHdr.magic >> 4 & 0xF, gLobbyRecvHdr.flag) == 0) {
        return;
    }
}

s32 LobbyReq_LobbyLeave(void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_LobbyLeave(void);

void LobbyReply_LobbyLeave(void);

s32 LobbyReq_Logout(void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Logout(void);

void LobbyReply_Logout(void);

s32 LobbyNet_GetErrText(char *dst);

void LobbySrvReq_Keepalive(void);

void LobbyPkt_Keepalive(void);

void LobbyNotify_ServerClose(void);

void LobbyNotify_DepartCancel(void);

void LobbyNotify_DepartError(void);

void LobbyNotify_ServerLeave(void);

u8 *LobbyMsg_GetU8(void *dst, u8 *src);

u8 *LobbyMsg_GetU16(void *dst, u8 *src);

u8 *LobbyMsg_GetU32(void *dst, u8 *src);

u8 *LobbyMsg_GetString(void *dst, u8 *src);

u8 *LobbyMsg_GetBytes(void *dst, u8 *src, u16 n);

u8 *LobbyMsg_GetBlob(void *dst, u16 max, u8 *src);

void LobbyMsg_ReadErrText(void);

u8 *LobbyMsg_ReadU8(void *dst);

u8 *LobbyMsg_RecvU16(void *dst);

u8 *LobbyMsg_ReadU32(void *dst);

u8 *LobbyMsg_ReadU8Str(void *first, void *second);

u8 *LobbyMsg_ReadU8U8(void *first, void *second);

u8 *LobbyMsg_ReadU16U8(void *first, void *second);

u8 *LobbyMsg_ReadU16U16(void *first, void *second);

u8 *LobbyMsg_ReadU16U32(void *first, void *second);

u8 *LobbyMsg_ReadU8U8Str(void *first, void *second, void *third);

u16 LobbyPkt_BeginCmd(LobbyPkt *pkt, u16 entry);

void LobbyPkt_Begin(LobbyPkt *pkt, u16 rawCode);

void LobbyPkt_SetFlag(LobbyPkt *pkt, u8 flag);

void LobbyPkt_SetError(LobbyPkt *pkt, u8 err);

void LobbyPkt_End(LobbyPkt *pkt);

void LobbyPkt_PutU8(LobbyPkt *pkt, u8 value);

void LobbyPkt_PutU16(LobbyPkt *pkt, u16 value);

void LobbyPkt_PutU32(LobbyPkt *pkt, u32 value);

void LobbyPkt_PutBytes(LobbyPkt *pkt, void *src, u16 n);

void LobbyPkt_PutBlob(LobbyPkt *pkt, void *src, u16 n);

void LobbyPkt_PutBlob2(LobbyPkt *pkt, void *src, u16 n);

void LobbyPkt_PutBytes2(LobbyPkt *pkt, void *src, u16 n);

s32 LobbyPkt_Send(LobbyPkt *pkt);

extern u8 gLobbyCmdHi[LOBBY_CMD_COUNT];
extern u8 gLobbyCmdLo[LOBBY_CMD_COUNT];
extern u8 gLobbyCmdKind[LOBBY_CMD_COUNT];
extern u8 gLobbyCmdFlag[LOBBY_CMD_COUNT];
extern void (*gLobbyCmdHandler[LOBBY_CMD_COUNT])(void);
