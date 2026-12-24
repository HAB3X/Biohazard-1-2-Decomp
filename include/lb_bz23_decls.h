/* BOTH GAMES | include > lb_bz23_decls.h */
#ifndef LB_BZ23_DECLS_H
#define LB_BZ23_DECLS_H

#include "common.h"

extern char gBadLobbyServers[][0x14];
extern char gChosenAccount[];
extern u8 gBadLobbyServerCount;
extern u8 gNetFront[];
extern u8 gLobbyScreen[]; /* the lobby's screen (0 to 9) */
void FrontEnd_ClearFade(void);

#endif
