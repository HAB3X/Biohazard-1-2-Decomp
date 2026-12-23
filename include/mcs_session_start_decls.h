/* BOTH GAMES | include > mcs_session_start_decls.h */
#ifndef MCS_SESSION_START_DECLS_H
#define MCS_SESSION_START_DECLS_H

#include "common.h"
#include "cngnet.h"

extern f32 kOneFifteenth;
void CCnNetMsg_CnWriteU16(CCnNetMsg *m, u16 v);
void CCnNetMsg_Construct(void *dst, void *src);
void mcsls_send_command_app_data(u8 *data, int n, int tag);
void CCnNetMsg_CnReadTop(CCnNetMsg *m);
void CCnNetMsg_CnClear(CCnNetMsg *m);
void mcsls_syssend_command_drop2(int dropped, int master);
int mcsls_send_size_get(CCnNetMsg *q);
int CCnNetMsg_CnGetBuffSizeLeft();
int CCnNetMsg_CnGetMsgSize();
int CCnNetMsg_CnGetReadSize();
u8 *CCnNetMsg_CnGetReadTopPtr(CCnNetMsg *m);
void CCnNetMsg_CnPurgeData(CCnNetMsg *m, int n);
int CnInetMcsReceive(s8 *out, s16 max);
f32 CCnNetMsg_CnReadNetTime();
void CCnNetMsg_CnRead();
void CCnNetMsg_CnReadSeek(CCnNetMsg *m, int n);
int CCnNetMsg_CnReadU16();
void mcsls_send_command_syncfrag(int flag);
void mcsls_set_status(int st);
void mcsls_set_error(int err, int errA, int errB);
void CCnNetMsg_CnWriteU8(CCnNetMsg *m, int v);
int CCnNetMsg_CnReadU8();
int CpInetTcpSend();
int mcsls_check_syncflag(int flag);
#ifdef VERSION_F2
extern s32 gMcsPeakQueueSize;
extern s32 gMcsSendPeaks[];
extern u8 gOptionsRoom[], gOptionsScenario[], D_003137BD[], D_003137BB[];
#endif

#endif
