/* BOTH GAMES | include > char_step_door.h */
#ifndef CHAR_STEP_DOOR_H
#define CHAR_STEP_DOOR_H

#include "common.h"
#include "doormot.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "gamedecl.h"
#include "char_action_steps.h"
#include "enums/actor_type.h"

/* What char_step_door.c uses. */
void Char_SaveStart();
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
void or_primary_motion_track_flags_82();
s32 Char_TakeMotionChange();
s32 Char_StepToDoorSpot();
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s32 is_session_offline();
s32 Motion_PassesFrame(DrawObjFull *o, u8 track, f32 frame, f32 speed);
void Actor_StartDoorModelProgram(void *o, u8 model);
void announce_own_player_left_room();
void Char_SetStopStatus();
void Npc_TakePartnerThroughDoor(DrawObjFull *o);
void Char_StartColorFade();
void Mtx_SetAngles();

#endif
