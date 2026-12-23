/* BOTH GAMES | include > lobby_connect_decls.h */
#ifndef LOBBY_CONNECT_DECLS_H
#define LOBBY_CONNECT_DECLS_H

#include "common.h"

extern s32 gLobbyRecvSize; /* its size still to come */
extern s8 gLobbyRecvHdrDone; /* 1 once the header is in */
extern s32 gLobbyRecvGot; /* bytes of the payload received */
extern s8 gLobbyRecvPart; /* the part's number, from 1 */

#endif
