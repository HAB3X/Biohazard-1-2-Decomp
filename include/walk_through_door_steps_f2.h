/* FILE 2 ONLY | include > walk_through_door_steps_f2.h */
#ifndef WALK_THROUGH_DOOR_STEPS_F2_H
#define WALK_THROUGH_DOOR_STEPS_F2_H

#include "row_views_f2.h"
#include "char_step_helpers_f2.h"
#include "doormot.h"
#include "motion_ref.h"

void announce_own_player_left_room();
extern f32 D_006E78FC[];        /* the last word of each DoorMot: the frame the door opens */
void Char_SetStopStatus();
void Npc_TakePartnerThroughDoor();
s32 Player_SetHealthClass();
s16 Geom_HeadingTo();
void start_actor_ce8_highbyte_increase();
void Actor_StartDoorModelProgram(void *o, u8 model);
MotRef *Char_GetMotionRef();
void Char_UnpackMotionRef(DrawObjFull *, MotInfo *, MotRef *);
void Actor_StartTrackMotionSet1(DrawObjFull *, s32, u16, f32, f32);
void Char_StartColorFade();
void Char_StepWalk();
void actor_action_one_states_09_0a_0b();
void Char_UpdateFloor();
f32 flAbs(f32);
s32 Char_ProbeAhead(DrawObjFull *o, s32 a, s32 b, f32 far);

s32 Char_SlideToDoorSpot(DrawObjFull *o);
void Char_StepWalkOutThroughDoor(DrawObjFull *o);
void Char_StepWaitAndWalkOut(DrawObjFull *o);
void Char_StepWalkInFromDoor(DrawObjFull *o);
void Char_StepWalkInUpToObstacle(DrawObjFull *o);
void Char_StepWalkOnThroughDoor(DrawObjFull *o);

#endif
