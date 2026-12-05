/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_login.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gLobbyRecvHdr recv_header
#define LobbySrvReq_6189 _cnet_RecvFromLbs_AnswerBillEstimate
#define LobbyNotify_CharaList _cnet_RecvFromLbs_NoticeUserId
#define NetLogin_Done __cnet_Login_Return
#define gLobbyNet CnetSys_w

#define LobbyReply_LoginInfo func_00556AB0
#define gLobbyRecvData recv_work
#define LobbyMsg_GetU8 GetRecvData8
#define LobbyMsg_GetString GetRecvDataString
#define Lobby_RouteMessage _cnet_Return_CallBack
#define LobbySrvReq_LoginNotice func_005566E0
#define LobbyMsg_GetU16 GetRecvData16
#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "mh2/lobby_globals.h"
#include "mh2/net_codes.h"

extern LobbyHdr gLobbyRecvHdr;
extern u16 gSrvSyncDelay;
extern char gServerIdMin[];
extern char gServerIdMax[];

void LobbyReply_Ping(void);

/* the notification 6131: the account's characters (task 0's onDone: kind 0, 1) */
// src: MH2 0x007072D0
// src: MH1 0x005AA690
void LobbyNotify_CharaList(void) {
    NetMsg msg;

    if (gLobbyNet.task[NET_TASK_LOGIN].active != 0) {
        __cnet_Recv_UserIDandHandle();
        msg.kind = 0;
        msg.flag = NET_PROGRESS_CHARAS;
        gLobbyNet.task[NET_TASK_LOGIN].onDone(msg, &msg);
    }
}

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

/* The notification 6104: ends the login task (NetLogin_Done) while it runs. */
// src: MH2 0x00707730
void LobbyNotify_LoginDone(void) {
    if (gLobbyNet.task[NET_TASK_LOGIN].active != 0) {
        NetLogin_Done();
    }
}

void LobbyNet_GetLoginNotice(NetLoginNotice *dst);

s32 LobbyNet_SendLoginNotice(u8 value);

void LobbyPkt_LoginNotice(u8 value);

s32 LobbyNet_SendLoginReady(void);

void LobbyReply_6143(void);

s32 LobbyReq_LoginInfo(void (*onReply)(NetMsg, NetMsg *));

s32 LobbyNet_GetLoginInfo(NetLoginInfo *dst);

s32 LobbyPkt_LoginInfo(void);

/* Ends the login task: onDone gets NET_PROGRESS_LOGIN_DONE. */
// src: MH2 0x00707C30
// src: MH1 0x005AADE0
void NetLogin_Done(void) {
    NetMsg msg;

    if (gLobbyNet.task[NET_TASK_LOGIN].active != 0) {
        msg.kind = 0;
        gLobbyNet.task[NET_TASK_LOGIN].active = 0;
        msg.flag = NET_PROGRESS_LOGIN_DONE;
        gLobbyNet.task[NET_TASK_LOGIN].state = NET_TASK_RUNNING;
        gLobbyNet.task[NET_TASK_LOGIN].onDone(msg, &msg);
    }
}

void LobbySrvReq_6189(void);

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

extern s8 D_0064C69C[];
extern u32 D_0064C690[];
extern u8 D_0068B534[], D_0068B535[];
extern s32 D_0064C6A0[], D_0064C6A4[];
extern u8 *D_0064C6A8[];
extern u8 D_0064D058[];
extern u8 D_006856D8[];
/* The reply to 614C: in parts, as 6105; once whole, u8, string into
 * gLobbyNet.loginInfo. */
void LobbyReply_LoginInfo(void)
{
    NetLoginInfo *info;
    u16 n;
    s32 len;
    u8 *cur;

    if (D_0064C69C[0] == 0) {
        if (D_0064C690[0] >= 2) {
            n = 0x600;
        } else {
            n = D_0068B534[0] << 8;
            n += D_0068B535[0];
            n -= D_0064C6A0[0];
        }
        if ((u32)(D_0064C6A4[0] - D_0064C6A0[0]) <= n) {
            n = D_0064C6A4[0] - D_0064C6A0[0] - 1;
        }
        len = n;
        memcpy(D_0064C6A8[0] + D_0064C6A0[0], gLobbyRecvData, len);
        D_0064C6A0[0] += len;
        if (D_0064C690[0] != 1) {
            return;
        }
        info = (void *)D_0064D058;
        cur = LobbyMsg_GetU8(&info->unk0, D_006856D8);
        LobbyMsg_GetString(info->text, cur);
    }
    Lobby_RouteMessage(NET_ROUTE_NONE);
}

extern u8 D_0064E05C[];
/*
 * The server's request 6105 at login: a text sent in parts of up to
 * LOBBY_RECV_MAX bytes (gLobbyNet.recvResult is 2 or more while more
 * follow, 1 for the last), gathered in gLobbyNet.rxBuf. Once whole: u8,
 * u16, string, string into gLobbyNet.loginNotice, the second string over
 * the first; then onDone gets NET_PROGRESS_NOTICE. The part's size is
 * built in n over three statements: written as one expression, the
 * compiler computes it with other registers than the game's code.
 */
void LobbySrvReq_LoginNotice(void)
{
    NetLoginNotice *notice;
    u16 n;
    s32 len;
    u8 *cur;
    NetMsg msg;

    if (gLobbyNet.task[NET_TASK_LOGIN].active != 0) {
        if (D_0064C690[0] >= 2) {
            n = 0x600;
        } else {
            n = D_0068B534[0] << 8;
            n += D_0068B535[0];
            n -= D_0064C6A0[0];
        }
        if ((u32)(D_0064C6A4[0] - D_0064C6A0[0]) <= n) {
            n = D_0064C6A4[0] - D_0064C6A0[0] - 1;
        }
        len = n;
        memcpy(D_0064C6A8[0] + D_0064C6A0[0], gLobbyRecvData, len);
        D_0064C6A0[0] += len;
        if (D_0064C690[0] == 1) {
            notice = (void *)D_0064E05C;
            cur = LobbyMsg_GetU8(&notice->unk0, D_006856D8);
            cur = LobbyMsg_GetU16(&notice->unk2, cur);
            cur = LobbyMsg_GetString(notice->text, cur);
            LobbyMsg_GetString(notice->text, cur);
            msg.kind = 0;
            msg.flag = NET_PROGRESS_NOTICE;
            gLobbyNet.task[NET_TASK_LOGIN].onDone(msg, &msg);
        }
    }
}
