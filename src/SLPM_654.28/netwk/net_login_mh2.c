/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_login.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gLobbyRecvHdr recv_header
#define LobbySrvReq_6189 _cnet_RecvFromLbs_AnswerBillEstimate

#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "mh2/lobby_globals.h"
#include "mh2/net_codes.h"

extern LobbyHdr gLobbyRecvHdr;
extern u16 gSrvSyncDelay;
extern char gServerIdMin[];
extern char gServerIdMax[];

void LobbyReply_Ping(void);

void LobbyNotify_CharaList(void);

void LobbyReply_CharaSelect(void);

s32 LobbyReq_HunterCard(void *src, u16 n, void (*onReply)(NetMsg, NetMsg *));

void LobbyReply_HunterCard(void);

s32 LobbyNet_GetUserCard(NetUser *dst);

void LobbyNotify_UserCard(void);

s32 LobbyReq_HunterCardPart(void *src, u16 n, u16 offset, void (*onReply)(NetMsg, NetMsg *));

void LobbyReply_HunterCardPart(void);

s32 LobbyNet_GetUserCardPart(NetUserCardPart *dst);

void LobbyNotify_UserCardPart(void);

s32 LobbyPkt_HunterCardPart(void *src, u16 n, u16 offset);

void LobbyNotify_LoginDone(void);

void LobbySrvReq_LoginNotice(void);

void LobbyNet_GetLoginNotice(NetLoginNotice *dst);

s32 LobbyNet_SendLoginNotice(u8 value);

void LobbyPkt_LoginNotice(u8 value);

s32 LobbyNet_SendLoginReady(void);

void LobbyReply_6143(void);

s32 LobbyReq_LoginInfo(void (*onReply)(NetMsg, NetMsg *));

s32 LobbyNet_GetLoginInfo(NetLoginInfo *dst);

s32 LobbyPkt_LoginInfo(void);

void LobbyReply_LoginInfo(void);

void NetLogin_Done(void);


/* The server's request 6189: nothing to do. */
// src: MH2 0x00707C80
// src: MH1-SYM lobby 0x005AAB20
void LobbySrvReq_6189(void) {

}

void LobbySrvReq_6138(void);

s32 LobbyReq_QuestRecord(void *src, s32 n, void (*onReply)(NetMsg, NetMsg *));

void LobbyReply_QuestRecord(void);

void LobbyPkt_LoginAuth(void);

void LobbyPkt_ClientInfo(void);

void LobbyPkt_CharaSelect(void);

void LobbyPkt_LoginReady(void);

s32 LobbyPkt_HunterCard(void *src, u16 n);

s32 LobbyPkt_Ping(void);

s32 __cnet_Recv_UserIDandHandle(void);

s32 LobbyReply_CharaSelectRead(void);

void LobbyPkt_LoginParams(void);

void LobbyReply_LoginParams(void);

void LobbyPkt_QnetTimeouts(void);

void LobbyReply_QnetTimeouts(void);

s32 LobbyReq_CharaSelectText(char *dst, s32 max, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyNet_GetCharaSelectText(s32 *dst);

void LobbyReply_CharaSelectText(void);

s32 LobbyPkt_CharaSelectText(void);

s32 LobbyReq_UserCardFetch(void *id, u16 size, u16 offset, void (*onReply)(NetMsg, NetMsg *));

void LobbyReply_UserCardFetch(void);

s32 LobbyNet_GetUserCardFetch(NetUserCardPart *dst);

s32 LobbyPkt_UserCardFetch(void *id, u16 size, u16 offset);

void LobbyNotify_LoginWebPage(void);

s32 LobbyNet_GetLoginWebPage(NetLoginWebPage *dst);

void LobbyNotify_ServerIdRange(void);

void LobbySrvReq_MemoryCheck(void);
