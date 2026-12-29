/* FILE 2 ONLY | include > room_entry_f2_decls.h */
#ifndef ROOM_ENTRY_F2_DECLS_H
#define ROOM_ENTRY_F2_DECLS_H

#include "common.h"

void Room_StepReadMembers();
void NetFront_ResetBackground();
extern s16 D_0062E234[];
void build_play_statistics();
extern u8 D_00306645[], D_005FFF42[];

int UsLobby_CloseRoom(int property, void (*cb)());
#endif
