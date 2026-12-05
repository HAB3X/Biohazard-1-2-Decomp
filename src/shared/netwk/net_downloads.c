/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_downloads.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define LobbyPkt_DlFileInfo __cnet_SendReq_SearchUser
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w

#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "netwk_ver.h"

extern void *gLobby68C0Buf;
extern u16 gLobbyServerNameSize;
extern u8 gLobby6138Data[];
extern u8 gLobby6149Byte;

s32 NetDlListTask_Start(void (*onDone)(NetMsg, NetMsg *));

void NetDlListTask_Run(s32 task);

void NetDlListTask_Steps(NetTask *task);

void NetDlListTask_Done(NetTask *task);

void NetDlListTask_Failed(NetTask *task);

void NetDlListTask_Step0(NetTask *task);

void NetDlListTask_Step1(NetTask *task);

void NetDlListTask_Step2(NetTask *task);

void NetDlListTask_Step3(NetTask *task);

void NetDlListTask_OnReply(NetMsg msg, NetMsg *msgRef);

s32 LobbyNet_GetDlFiles(u8 *count, NetDlFile **files);

s32 NetDlFileTask_Start(u8 file, u8 *buf, s32 size, void (*onDone)(NetMsg, NetMsg *));

void NetDlFileTask_Run(s32 task);

void NetDlFileTask_Steps(NetTask *task);

void NetDlFileTask_Done(NetTask *task);

void NetDlFileTask_Failed(NetTask *task);

void NetDlFileTask_Step0(NetTask *task);

void NetDlFileTask_Step1(NetTask *task);

void NetDlFileTask_Step2(NetTask *task);

void NetDlFileTask_OnReply(NetMsg msg, NetMsg *msgRef);

/*
 * Sends 6882 as a request; onReply gets its reply. Returns the request's
 * slot, -1 if none is free.
 */
// src: MH2 0x007018F0
s32 LobbyReq_DlData(u8 value, s32 off, s32 n, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = LobbyPkt_DlData(value, off, n);
        return i;
    }
    return -1;
}

void LobbyReply_DlData(void);

s32 LobbyPkt_DlData(u8 value, s32 off, s32 n);

s32 LobbyReq_DlList(void (*onReply)(NetMsg, NetMsg *));

void LobbyReply_DlList(void);

s32 LobbyPkt_DlList(void);

s32 LobbyReq_DlFileInfo(u8 value, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_DlFileInfo(u8 value);

void LobbyReply_DlFileInfo(void);

void LobbyNotify_ServerMessage(void);

void LobbyReply_68A0(void);

void LobbyReply_68A1(void);

s32 LobbyReq_SaveSummaryBegin(u8 value, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_SaveSummaryBegin(u8 value);

void LobbyReply_SaveSummaryBegin(void);

s32 LobbyReq_SaveSummaryPart(u8 value, u8 subStep2, s32 src, u16 n, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_SaveSummaryPart(u8 value, u8 subStep2, s32 src, u16 n);

void LobbyReply_SaveSummaryPart(void);

s32 LobbyNet_GetSaveSummaryPart(u8 *out);

s32 LobbyReq_TownData(u8 i, u8 *dst, s32 max, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_TownData(u8 value);

void Bits16_Set(u16 *slotMask, s32 i);

void LobbyReply_TownData(void);

s32 LobbyNet_GetTownData(u8 *slot);

s32 LobbyNet_SetSlotBuf(u8 i, char *buf, s32 n);

s32 LobbyReq2_TownData(u8 i, void (*onReply)(NetMsg, NetMsg *));

void LobbyNotify_TownDataChangedOnReply(NetMsg msg, NetMsg *msgRef);

void LobbyNotify_TownDataChanged(void);

s32 LobbyReq_ServerName(void *src, void *buf, s32 size, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_ServerName(void *src);

void LobbyReply_ServerName(void);

void LobbyReply_6144(void);

void LobbyReply_6145(void);

void LobbyReply_6146(void);

void LobbyPkt_6138(void);

s32 LobbyPkt_QuestRecord(void *src, s32 n);

void LobbyReply_6417Read(void);

void LobbyReply_Level1SearchInfoRead(void);

int GetRecvData8();
int GetRecvData32();
int GetRecvDataOption3();
void _cnet_Return_CallBack();
extern s8 D_0064C69C[];
extern u8 recv_work[];
extern u8 D_00687898[];
extern u32 D_0068789C[], D_006878A0[];
typedef struct { u32 unk0; u32 got; u32 base; } NetPieceW;
typedef struct { u8 unk0[BY_GAME(0x3C068, 0x3676C)]; NetPieceW piece[1]; } NetPieceTbl;

void func_005D1190(void) {
    u8 id;
    u32 at;
    u32 len;

    if (D_0064C69C[0] == 0) {
        s32 p;
        NetPieceW *e;
        u32 dst;

        p = GetRecvData8(&id, recv_work);
        p = GetRecvData32(&at, p);
        p = GetRecvData32(&len, p);
        e = &((NetPieceTbl *)&CnetSys_w)->piece[id];
        dst = e->base + at;
        e->got += len;
        GetRecvDataOption3(dst, (u16)len, p);
        D_00687898[0] = id;
        D_0068789C[0] = at;
        D_006878A0[0] = len;
    }
    _cnet_Return_CallBack(0);
}
