/* BOTH GAMES | include > actor_motion_by_layout.h */
#ifndef ACTOR_MOTION_BY_LAYOUT_H
#define ACTOR_MOTION_BY_LAYOUT_H

/* What the start and advance of an actor's motion uses. */

#include "common.h"
#include "enums/actor_type.h"
#include "thing.h"
#include "object.h"
#include "motion.h"
#include "gamedecl.h"
#include "player_13_decls.h"
#include "motion_slots.h"

s32 advance_track_and_extract_motion(DrawObjFull *o, u16 track, f32 tick);
s8 Actor_AdvanceMainMotion(DrawObjFull *o, f32 tick);
s32 Actor_StartMotionTrack(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
void Actor_StartWholeModelMotion(DrawObjFull *o, u16 *set, s32 motion, f32 start, f32 blend);

#endif
