/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/gm_sub/qnet.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gQNet D_00720BD3

#include "mh2/common.h"
#include "mh2/qnet.h"
#include "mh2/libc.h"
#include "mh2/libkernl.h"

extern QNet gQNet;
extern QNetBuf gQNetRecv;
extern QNetBuf gQNetGameRecv;
extern QNetBuf gQNetGameSend;
extern QNetBuf gQNetSysRecv;
extern QNetBuf gQNetSysSend;
extern u8 gQNetRecvData[1024];
extern u8 gQNetGameRecvData[16384];
extern u8 gQNetGameSendData[4096];
extern u8 gQNetSysRecvData[1024];
extern u8 gQNetSysSendData[1024];
extern u8 gQNetMsg[512];
extern f32 gQNetPing[4];
extern u8 gQNetPingCounts[4];

u16 Swap16(u16);

void QuestNet_Clock(f32 *time, s64 *lastClock);

s32 QuestNet_SendError(QNet *net, s32 err, s32 detail);

s32 QuestNet_RecvError(QNet *net, s32 err, s32 detail);

s32 QuestNet_LinkError(QNet *net, s32 err, s32 detail);

s32 QuestNet_Loopback(QNet *net, u8 *data, s32 len, u8 type);

s32 QuestNet_Send(QNet *net, QNetBuf *queue, u8 type);

void QuestNet_SetPeerState(QNet *net, u8 peer, u8 state);

void QuestNet_DropPeers(QNet *net, u8 *states);

s32 QuestNet_Queue(QNet *net, QNetBuf *buf, void *msg);

s32 QuestNet_SysAlive(QNet *net);

s32 QuestNet_SysReady(QNet *net, u8 timeout);

s32 QuestNet_SysUnready(QNet *net);

s32 QuestNet_SysLeave(QNet *net);

s32 QuestNet_SysTime(QNet *net);

s32 QuestNet_SysTimeReply(QNet *net, f32 time, u8 asker);

s32 QuestNet_OnSysMsg(QNet *net, u8 from, QNetSysMsg *msg);

s32 QuestNet_OnGameMsg(QNet *net, u8 from, u8 *msg);

s32 QuestNet_OnPacket(QNet *net, u8 peer, u8 flags, u8 *states);

s32 QuestNet_Dispatch(QNet *net, u8 from, u8 flags, u8 *data, u8 len);

s32 QuestNet_CheckSeq(QNet *net, QNetHdr *hdr);

s32 QuestNet_Parse(QNet *net, u8 *data, s32 len, QNetHdr *out);

s32 QuestNet_ProcessQueue(QNet *net, QNetBuf *buf);

s32 QuestNet_Recv(QNet *net);

s32 QuestNet_EverySecond(QNet *net);

s32 QuestNet_ResetTotals(QNet *net);

s32 QuestNet_CheckTimeouts(QNet *net);

void QuestNet_UnreadyAll(QNet *net);

s32 QuestNet_UpdateJoin(QNet *net);

void QuestNet_Update(QNet *net);

void QuestNet_Init(QNetConfig *cfg);

s32 QuestNet_IsActive(void);

s32 QuestNet_GetState(void);


/* 1 while the session runs (QNET_STATE_RUN). */
// src: MH2 0x008FE980
s32 QuestNet_IsRunning(void) {
    return gQNet.state == QNET_STATE_RUN;
}

u8 QuestNet_GetCount(void);

s32 QuestNet_GetError(void);

s32 QuestNet_CanSend(void);

s32 QuestNet_GetPing(u8 peer);

s32 QuestNet_NoPeerReady(void);

void QuestNet_Post(void *msg);

void QuestNet_Flush(void);

void QuestNet_Receive(void);

void QuestNet_Tick(void);

void QuestNet_Ready(u8 timeout);

void QuestNet_Unready(void);

void QuestNet_Leave(void);

void QuestNet_Close(void);
