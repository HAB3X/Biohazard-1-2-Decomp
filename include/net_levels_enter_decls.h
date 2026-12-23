/* BOTH GAMES | include > net_levels_enter_decls.h */
#ifndef NET_LEVELS_ENTER_DECLS_H
#define NET_LEVELS_ENTER_DECLS_H

#include "common.h"

int __cnetSub_Set_BgProcess();
int __cnet_SendReq_PieceEntry(int kind, u16 id);
/* The plaza, lobby and room chosen while the request to enter it is out. */
extern s8 D_0064FF42[], D_0064FF43[], D_0064FF44[];

#endif
