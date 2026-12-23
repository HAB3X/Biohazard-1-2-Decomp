/* BOTH GAMES | include > mcs_session_update_decls.h */
#ifndef MCS_SESSION_UPDATE_DECLS_H
#define MCS_SESSION_UPDATE_DECLS_H

#include "common.h"
#include "cngnet.h"

void mcsls_recv(void);
void mcsls_send(void);
extern u8 _mcs_recv_que[][4096];
extern f32 mcsls_byte_send_time; /* 1/600 s: the session sends at most 600 bytes a second */
int CnInetMcsInitialize(int sock);
int CCnNetMsg_CnReadU8(void *);
f32 CngNetTimeGet(void);
void mcsls_set_error(int err, int errA, int errB);
extern CCnNetMsg tcp_recv_buff, udp_send_buff, rudp_send_buff, mcs_recv_que[];
extern u8 _tcp_recv_buff[], _tcp_send_buff[], _udp_send_buff[], _rudp_send_buff[], _app_send_que[], _app_recv_que[];
#ifdef VERSION_F2
extern s32 gMcsPeakQueueSize, D_0024AE18, D_00249560;
extern s32 gMcsSendPeaks[];        /* [1]: the most sent in one second, [2]: when */
extern f32 mcsls_timeout_default; /* seconds without a queue flush that end the session */
extern u8 gOptionsScenario[], gOptionsRoom[], D_003137BB[], D_003137BD[];
#else
extern s32 D_0023BBEC, D_0023BBE8;
#endif

#endif
