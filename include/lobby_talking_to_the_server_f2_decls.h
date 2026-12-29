/* FILE 2 ONLY | include > lobby_talking_to_the_server_f2_decls.h */
#ifndef LOBBY_TALKING_TO_THE_SERVER_F2_DECLS_H
#define LOBBY_TALKING_TO_THE_SERVER_F2_DECLS_H

#include "common.h"
#include "netwk_front.h"

void RoomMembers_TakeList(NetResult res);
void RoomPlayers_TakeCount(NetResult res);
void ChatLog_AddMessage(char *, char *, char *, s32, s32, s32, s32);
extern s32 D_0064C69E[];
extern u8 D_0064C6E0[];
void Cnet_SendAfterEchoTest(void);
extern u8 D_0064C4E8[];
void Lbs_AnswerMatchRecord(void);
extern s8 D_0064C69C[];
extern u8 D_00638E42[];
extern s32 D_00671A20[];
extern s32 D_00671A24[];
extern s32 D_0063C54C[];
extern u16 D_0064FF3E[];
extern u8 D_006500CE[];
extern s32 D_0064FF40[];
extern u8 D_00654904[];
extern u8 D_00654905[];
extern s32 D_00654906[];
extern u16 D_0067E498[];
extern u16 D_0067E49A[];
extern u16 D_0067E49C[];
extern u8 D_0067E49F[];
int UserSearch_RequestByIdF2(int);
s32 func_703A40();
extern s32 D_006850D0[];
extern s32 D_0066BE14[];
/* how many frames the send window may stall before the session ends (File 1 has 900 fixed) */
extern s32 gStallLimitFrames;
extern f32 gStallLimitSeconds; /* the second limit, in seconds */
extern u8 recv_work[];

#endif
