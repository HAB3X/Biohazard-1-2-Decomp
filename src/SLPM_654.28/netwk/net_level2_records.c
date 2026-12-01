/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level2_records.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define LobbyMsg_GetU8 GetRecvData8
#define LobbyMsg_ReadU8U8Rest __cnet_Recv_RuleControl
#define LobbyReq_Level2PassEditable cnLBS_Read_RoomPasswordPermission
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w
#define gLobbyRecvData recv_work

#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "mh2/item.h"
#include "mh2/scene.h"
#include "mh2/em.h"
#include "mh2/player.h"
#include "mh2/save.h"
#include "mh2/pad.h"

char *strcpy(char *, const char *);
s32 memcmp(void *a, void *b, u32 n);

s32 LobbyNet_GetUserInOut(NetUser *dst);

void LobbyNotify_Level2UserIn(void);

void LobbyNotify_Level2UserOut(void);

s32 NetLevel2RecsTask_Start(u16 id, void (*onDone)(NetMsg, NetMsg *));

void NetLevel2RecsTask_Run(s32 task);

void NetLevel2RecsTask_State0(NetTask *task);

void NetLevel2RecsTask_State1(NetTask *task);

void NetLevel2RecsTask_State2(NetTask *task);

void NetLevel2RecsTask_Done(NetTask *task);

void NetLevel2RecsTask_Failed(NetTask *task);

void NetLevel2RecsTask_S0Step0(NetTask *task);

void NetLevel2RecsTask_S0Step1(NetTask *task);

void NetLevel2RecsTask_S0Step2(NetTask *task);

void NetLevel2RecsTask_S0Step3(NetTask *task);

void NetLevel2RecsTask_S0Step4(NetTask *task);

void NetLevel2RecsTask_S0Step5(NetTask *task);

void NetLevel2RecsTask_S1Step0(NetTask *task);

void NetLevel2RecsTask_S1Step1(NetTask *task);

void NetLevel2RecsTask_S1Step2(NetTask *task);

void NetLevel2RecsTask_S1Step3(NetTask *task);

void NetLevel2RecsTask_S1Step4(NetTask *task);

void NetLevel2RecsTask_S1Step5(NetTask *task);

void NetLevel2RecsTask_S1Step6(NetTask *task);

void NetLevel2RecsTask_S2Step0(NetTask *task);

void NetLevel2RecsTask_S2Step1(NetTask *task);

void NetLevel2RecsTask_S2Step2(NetTask *task);

void NetLevel2RecsTask_S2Step3(NetTask *task);

void NetLevel2RecsTask_S2Step4(NetTask *task);

void NetLevel2RecsTask_S2Step5(NetTask *task);

void NetLevel2RecsTask_OnReply(NetMsg msg, NetMsg *msgRef);

void NetLevel2RecsTask_OnRecReply(NetMsg msg, NetMsg *msgRef);

s32 LobbyReq_Level2RecCount(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level2RecCount(u16 id);

void LobbyReply_Level2RecCount(void);

s32 LobbyReq_Level2NameEditable(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level2NameEditable(u16 id);

void LobbyReply_Level2NameEditable(void);


/* 6602 for third-level entry id */
// src: MH2 0x00716950
// src: MH1 0x005A5CF0
s32 LobbyReq_Level2PassEditable(s32 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_RoomPasswordPermission(id);
        return i;
    }
    return -1;
}

void LobbyReply_Level2PassEditable(void);

s32 __cnet_SendReq_RoomPasswordPermission(u16 id);

s32 LobbyReq_Level2Locked(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList2_GetLocked(u16 id, u8 *out);

s32 LobbyPkt_Level2Locked(u16 id);

void LobbyReply_Level2Locked(void);

s32 LobbyReq_Level2Users(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList2_GetUser(u16 i, char *id, char *name, u8 *text);

s32 LobbyPkt_Level2Users(u16 id);

void LobbyReply_Level2Users(void);

void LobbyReply_Level2Users_Users(void);

s32 LobbyReq_Level2RecName(u16 id, u8 i, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level2RecName(u16 id, u8 i);

void LobbyReply_Level2RecName(void);

s32 LobbyReq_Level2RecChoiceCount(u16 id, u8 i, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level2RecChoiceCount(u16 id, u8 i);

void LobbyReply_Level2RecChoiceCount(void);

s32 LobbyReq_Level2RecDefault(u16 id, u8 i, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level2RecDefault(u16 id, u8 i);

void LobbyReply_Level2RecDefault(void);

s32 LobbyReq_Level2RecEditable(u16 id, u8 i, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level2RecEditable(u16 id, u8 i);

void LobbyReply_Level2RecEditable(void);

s32 LobbyReq_Level2RecChoiceName(u16 id, u8 i, u8 j, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level2RecChoiceName(u16 id, u8 i, u8 j);

void LobbyReply_Level2RecChoiceName(void);

s32 LobbyReq_Level2RecChoiceValues(u16 id, u8 i, u8 j, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level2RecChoiceValues(u16 id, u8 i, u8 j);

void LobbyReply_Level2RecChoiceValues(void);


/* reads u8 i, u8 j of the message received; *p: what follows */
// src: MH2 0x00717B40
// src: MH1 0x005A9130
void LobbyMsg_ReadU8U8Rest(u8 *i, u8 *j, u8 **rest) {
    *rest = LobbyMsg_GetU8(j, LobbyMsg_GetU8(i, gLobbyRecvData));
}

void LobbyReply_6409(void);

s32 LobbyReq_Level2Members(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList2_GetMembers(s32 id, u16 *memberCount, u16 *extra);

void LobbyReply_Level2Members(void);

void LobbyNotify_Level2MembersNotify(void);

s32 LobbyPkt_Level2Members(u16 id);

void LobbyReply_6413(void);

void LobbyNotify_6414(void);

s32 LobbyReq_Level2TextEditable(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level2TextEditable(u16 id);

void LobbyReply_Level2TextEditable(void);

s32 LobbyReq_Level2Quest(u16 id, u8 *values, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level2Quest(u16 id, u8 *values);

void LobbyReply_Level2Quest(void);

void LobbyNotify_Level2Kick(void);

s32 NetLevel2RecsTask_GetRecs(s32 unused, NetRecs2 *dst);

void LobbyReply_6507(void);

s32 LobbyReq_Level2Kind(u16 id, void (*onReply)(NetMsg, NetMsg *));

void LobbyReply_Level2Kind(void);
