/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_party.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define LobbyPkt_BeginCmd SetSendCommand
#define LobbyPkt_End SetSendCommandLen
#define LobbyPkt_Send Write_Socket
#define gLobbyPkt send_work

#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "mh2/arena.h"

extern u8 gNetPartyFetchIdx;

void LobbyNotify_PartyReady(void);

s32 LobbyPkt_QuestPaid(void);

void LobbyReply_640E(void);

s32 LobbyReq_SetOut(u8 value, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_SetOut(u8 value);

void LobbyReply_SetOut(void);

s32 NetPartyTask_Start(void (*onDone)(NetMsg, NetMsg *));

void LobbyReply_PartyCount(void);

void LobbyReply_PartySelf(void);

void LobbyReply_PartyMember(void);

void LobbyReply_PartyMemberValues(void);

void LobbyReply_PartyRoom(void);

void LobbyReply_PartyText(void);

void LobbyReply_PartyServer(void);

void NetPartyTask_Finish(NetMsg msg);

s32 LobbyPkt_PartyCount(void);

void LobbyPkt_PartySelf(u8 value);

void LobbyPkt_PartyMember(u8 value);

void LobbyPkt_PartyMemberValues(u8 value);

void LobbyPkt_PartyText(void);

/* 6915 */
// src: MH2 0x0070AAD0
void LobbyPkt_PartyRoom(void) {
    LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_PARTY_ROOM);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
}

void LobbyPkt_PartyServer(void);

s32 LobbyPkt_PartyFail(void);

s32 LobbyNet_GetParty(NetParty *dst);

void LobbyNet_GetPartyAddr(s32 *addr, s16 *port);

extern s8 D_0064C69C[];
extern u8 D_006878A4[], D_006878A8[];
extern u8 recv_work[];
s32 GetRecvData8(u8 *, u8 *);
s32 GetRecvDataOption3(u8 *, s32, s32);
void _cnet_Return_CallBack(s32);

void func_0055F9C0(void) {
    if (D_0064C69C[0] == 0) {
        u8 count;
        s32 i;
        u8 *e;
        s32 r = GetRecvData8(&count, recv_work);

        D_006878A4[0] = count;
        for (e = D_006878A8, i = 0; i < count; e += 0x10C, i++) {
            r = GetRecvDataOption3(e, 8, r);
            r = GetRecvDataOption3(e + 8, 0x10, r);
            r = GetRecvDataOption3(e + 0x1C, 0xF0, r);
        }
    }
    _cnet_Return_CallBack(0);
}
