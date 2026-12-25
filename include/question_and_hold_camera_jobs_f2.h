/* FILE 2 ONLY | include > question_and_hold_camera_jobs_f2.h */
#ifndef QUESTION_AND_HOLD_CAMERA_JOBS_F2_H
#define QUESTION_AND_HOLD_CAMERA_JOBS_F2_H

#include "common.h"
#include "game.h"
#include "job.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

typedef struct {
    u8 unk0[5];
    u8 current;         /* 0x05 */
    s16 forcedTime;     /* 0x06 */
    u8 unk8[8];
} RoomCamsNow;

extern DrawObjFull gPlayers[];
extern u32 gEventFlags[];
extern PlayerByte D_47C804[];
extern PlayerWord D_47C8E8[];
extern s8 D_00491359[];
extern CameraByte gRoomCameraUse[];
extern u8 gRoomCamerasCurrent[];
extern RoomCamsNow gRoomCameras;
extern s16 gForcedCameraTime[];
extern u32 D_0048ACD0[];
extern u8 gGamePlayerNo[];

s32 Player_IsBusyOrFlagged(void);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Job_Clear();
void Camera_ForceRoomCamera(u8 n, u16 v);
void Prompt_ShowMessage();
void Prompt_StartChoice();
s8 Prompt_StepChoice();
void Prompt_ShowMessageAndConfirm();
void set_or_clear_auxiliary_spk_bit();

void Job_AskThenShowTwoCameras(Job *j);
void Job_HoldPlayerWithCamera(Job *j);

#endif
