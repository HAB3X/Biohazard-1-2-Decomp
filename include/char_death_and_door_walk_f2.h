/* FILE 2 ONLY | include > char_death_and_door_walk_f2.h */
#ifndef CHAR_DEATH_AND_DOOR_WALK_F2_H
#define CHAR_DEATH_AND_DOOR_WALK_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "motion_ref.h"
#include "effect.h"

extern RoomObjRec gRoomObjects[];
extern MotRef D_0071DE98[];

s32 Char_CheckZonesAndIdle();
void ItemSlot_PutAway(u8 slot);
s32 is_session_submode_1_or_2();
s32 Char_TakeMotionChange();
void Char_SaveStart();
void Char_SendUpdate();
void or_primary_motion_track_flags_82();
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m);
s32 is_session_offline();
void Char_Heal();
s32 is_locally_controlled_actor();
s32 Char_DropHeldItems();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);
void Char_StepCollapse();
void Char_StepTerminalMotion();
void Player_DieWithoutMotion();
void Char_StepDeathFall();
void Char_StepDead();
void Char_RemoveFromPlayA();
void Char_RemoveFromPlayB();
void Char_RemoveFromPlayQuietly();
void Char_RemoveFromPlayC();
void Char_StepLeaveGame();
void Char_StartCollapseA();
void Char_StartCollapseB();
DrawObjFull *Char_GetLinked();
u16 Char_GetNetId(DrawObjFull *o);
s32 turn_actor_yaw_to_stick_heading();
void clear_answer_and_send_item_message(DrawObjFull *o, u8 kind, u8 item);
void ItemSlot_RemoveActor();
s32 Item_RemoveFromRoomForActor();
void Char_StepWalk();

void Char_RunDeathAction(DrawObjFull *o);
void Char_StepWalkOnFromSpot(DrawObjFull *o);
void Char_StepTakeHoldToPush(DrawObjFull *o);
s32 Char_CheckShoulderedStep(DrawObjFull *o);
s32 Char_CheckTakeItemStep(DrawObjFull *o);
DrawObjFull *Char_TakeIfNearer(DrawObjFull *o, DrawObjFull *p, f32 *best, s32 how);

#endif
