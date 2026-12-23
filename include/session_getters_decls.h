/* BOTH GAMES | include > session_getters_decls.h */
#ifndef SESSION_GETTERS_DECLS_H
#define SESSION_GETTERS_DECLS_H

#include "common.h"
#include "cngnet.h"

extern u8 m_bTimerInitialized;
extern s32 old_time;
extern f32 total_time;
extern double D_00239C80; /* 1.0256 */
extern u8 aq_receive_buff[];
extern u8 aq_send_buff[];
void CngNetMcsP2PInit(CNGP2P *p);
int CngNetAQConnectIdGet();

#endif
