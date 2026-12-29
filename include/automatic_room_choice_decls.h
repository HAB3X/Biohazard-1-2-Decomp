/* BOTH GAMES | include > automatic_room_choice_decls.h */
#ifndef AUTOMATIC_ROOM_CHOICE_DECLS_H
#define AUTOMATIC_ROOM_CHOICE_DECLS_H

#include "common.h"

void LobbyList_Step();
void QuickEntry_Enter(u8 *);
void QuickEntry_MakeRoom(u8 *);
void MatchStart_Run();
void do_nothing_a();
void leave_joined_room_after_fade();
void update_lobby_avatars(void);
s32 FrontEnd_HandleRequests(u8*);
void QuickEntry_PickRoom();
void show_notice_then_return_to_menu();
s32 cnLbc_CheckInFloorOrder(s32);
#ifdef VERSION_F2
void AutoRoom_ChooseCharacter();
s32 run_chat_line(void);
#endif
#ifdef VERSION_F2
void RoomEntry_Run();
#endif
#ifdef VERSION_F2
void func_005D2B80();
#endif

#endif
