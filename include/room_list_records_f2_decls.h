/* BOTH GAMES | include > room_list_records_f2_decls.h */
#ifndef ROOM_LIST_RECORDS_F2_DECLS_H
#define ROOM_LIST_RECORDS_F2_DECLS_H

#include "common.h"

extern u8 D_0062CAE0[];
int Lobby_ReadPlazaJoinedUsers();
extern u8 gLobbyRecords[];
int Lobby_ReadLobbyJoinedUsers();
extern u8 PlazaInfo[];
int Lobby_ReadRoomName();
int Lobby_ReadRoomJoinedUsers();
extern s32 D_0062E682[];
extern s8 gNetFrontStep[], gNetFrontStep2[];

#endif
