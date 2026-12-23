/* BOTH GAMES | include > session_messages_decls.h */
#ifndef SESSION_MESSAGES_DECLS_H
#define SESSION_MESSAGES_DECLS_H

#include "common.h"
#include "cngnet.h"

extern s32 _mcs_sock;
extern u8 _mcs_recv_buff[];
extern CCnNetMsg mcs_recv_buff;
void CngNet_MSG_Read(CNGMSG *m, u8 *dst, int n);
void CngNet_MSG_WriteU16(CNGMSG *m, u16 v);
int CCnNetMsgBob_CnReadU16(void *);
int CCnNetMsgBob_CnReadU8(void *);

#endif
