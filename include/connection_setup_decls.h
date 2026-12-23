/* BOTH GAMES | include > connection_setup_decls.h */
#ifndef CONNECTION_SETUP_DECLS_H
#define CONNECTION_SETUP_DECLS_H

#include "common.h"
#include "capcom/net_tcp.h"

extern NetConnInfo PppStatusv; /* the PPP status read when the session starts */
extern NetMsgState InetSys;
extern u8 InetGame[0x14];
/* +4: the session's socket (-1: none); the lobby code reaches the same word through a symbol of its own */
extern u8 ConnWork[0x2C];
extern s32 gConnSocket[];   /* ConnWork + 4: the socket */
extern NetDevice *CurDevice;
extern char MyDomain[0x100]; /* the domain name */
#ifdef VERSION_F2
extern u8 D_0032CE82[];         /* InetGame + 2 */
#endif

#endif
