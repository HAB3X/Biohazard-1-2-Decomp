/* BOTH GAMES | include > mcs_session_sync_decls.h */
#ifndef MCS_SESSION_SYNC_DECLS_H
#define MCS_SESSION_SYNC_DECLS_H

#include "common.h"
#include "cngnet.h"

void CCnNetMsg_CnWriteNetTime(CCnNetMsg *, f32);
void CCnNetMsg_CnWriteU8(CCnNetMsg *m, int v);
#ifdef VERSION_F2
void InetDbgPrint(int level, int id, int flags, char *format, ...);
extern char D_00243950[];
#endif

#endif
