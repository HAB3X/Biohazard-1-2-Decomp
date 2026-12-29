/* FILE 2 ONLY | include > room_steps_f2_decls.h */
#ifndef ROOM_STEPS_F2_DECLS_H
#define ROOM_STEPS_F2_DECLS_H

#include "common.h"
#include "netwk_front.h"

void func_005B3DB0();
extern u16 D_0062DCC2[];
void func_005D2B90(void);
void RoomSlots_Build(void);
void Room_TakeEnterLevelsAnswer();
void Room_UiBuildTasks(void *);
void Lb_mix_init_member(void);
extern u8 gLobbyFloor[];
extern NetPlazaInfo gRoomRecords[];
extern char tmp_friend_data[];
void NetFront_ResetBackground();
int Lobby_AskMatchEntry();
int LobbyReq_EnterLevels(u16 plaza, u16 lobby, u16 room, void (*done)());
s32 cnLbc_CheckInFloorOrder(s32);
s32 cnLBS_MatchStart(void);
void init_dir3_room_frontend(void);
void FrontEnd_ResetToSecondScreen(void);
s32 input_pressed(s32);
void *strncpy(void *dst, const void *src, u32 n);
extern u16 D_005E81A0[][2], D_005E81A2[][2];
extern u16 D_0024AA00[2], D_0024AA04[2];
extern u8 D_0062E231[], f2_D_0062E239[], f2_D_0062E23C[], D_0062E680[], D_0062E674[];
extern s8 gNetFront[], gNetFrontStep[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern u16 D_0062E682[], D_0062E684[];
extern u8 D_0062E765[], D_0062E767[];
extern s32 D_0062E76C[], D_0062E770[], gRoomRestTime[];
extern s32 gNetPad[], gNetPadPressed[], gNetPadRepeat[];

#endif
