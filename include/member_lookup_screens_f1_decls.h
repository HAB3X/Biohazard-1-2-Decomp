/* FILE 1 ONLY | include > member_lookup_screens_f1_decls.h */
#ifndef MEMBER_LOOKUP_SCREENS_F1_DECLS_H
#define MEMBER_LOOKUP_SCREENS_F1_DECLS_H

#include "common.h"

void cnLBS_Get_SerchUserPlace(u16 *, u16 *, u16 *, u8 *);
s32 MemberPage_AddFriends(u8 *);
s32 cnLBS_Read_RoomAllocation();
void init_dir3_room_frontend(void);
int LobbyReq_EnterLevels(u16 plaza, u16 lobby, u16 room, void (*done)());
void MemberList_FillFromChat(u8 *);

void FriendList_DrawSaved();
void FriendWidget_Light();
void UserSearch_DrawTexts();
void func_005B9290();

#endif
