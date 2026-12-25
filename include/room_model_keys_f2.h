/* FILE 2 ONLY | include > room_model_keys_f2.h */
#ifndef ROOM_MODEL_KEYS_F2_H
#define ROOM_MODEL_KEYS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "vu0.h"

extern u8 gOptionsHalfRate[];
extern RoomModelMats D_00470090;
extern SwayKey *D_0024A624;
extern SwayKey *D_0024A3B0;

void PlayerFlag_Put(u32 n, s32 on, u8 player);
void request_bank2_sound_remapped();
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 Task_Free();
void bind_model_slot_to_pose();
void Model_ClearSlotFlag();

void ModelTask_MoveByKeysThenFlag(SwayTask *t);
void ModelTask_TurnByKeys(SwayTask *t);

#endif
