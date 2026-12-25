/* FILE 2 ONLY | include > thanatos_walk_steps_f2.h */
#ifndef THANATOS_WALK_STEPS_F2_H
#define THANATOS_WALK_STEPS_F2_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "actor_f2.h"
#include "row_views_f2.h"
#include "thanatos_work_f2.h"

extern u8 gFrameStep;
extern s16 D_0023B2F8[4];
extern s16 D_0074CC2C[];
extern s16 D_00707EA6[];
extern u8 D_24A2D8[8];
extern s16 gSharedLoopCounter;
extern ActorF2 *gThanatosTarget;
extern f32 gThanatosDx;
extern f32 gThanatosDz;
extern f32 gThanatosDistance;
extern DrawObjFull gPlayers[];

s32 Enemy_PickTarget(Thing *t, s32 a);
s8 Nav_NeighbourToward(f32 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s32 Enemy_IsInView();
u16 random_number(s32 n);
void or_primary_motion_track_flags_82();
void Thanatos_ChooseNext();
s16 Enemy_TurnTowardPosF2(Thing *t, void *goal, s16 step, u16 view, s8 b);
s32 Enemy_IsRunHere();
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 notice_if_run_by_this_machine(Thing *t, void *p, s32 a, s32 b, f32 c);
f32 Math_SafeSqrt(f32 x);
u8 Actor_IsAtSavedPoint();
void Thanatos_StartGoHome();
void Actor_ClearTrackRestartMarks();
void Actor_SetTrackRestartMarks();
s32 Thanatos_SlideToSpot();
s32 func_006C21E0();
void Thanatos_PickAttack();
s32 Thanatos_PickRoomNode();
u8 Thanatos_CanKeepTarget();
s32 Enemy_IsTargetBlocked();
s8 resolve_actor_route_goal();
s32 func_006D2460();
s32 filter_kind_by_distance();
void request_spatial_actor_sound_bank12();

void Thanatos_StepWalkAbout(ActorF2 *o);
void Thanatos_StepGoToSpot(ActorF2 *o);
void Thanatos_StepGoAfterTarget(ActorF2 *o);
void Thanatos_StepRunAfterTarget(ActorF2 *o);

#endif
