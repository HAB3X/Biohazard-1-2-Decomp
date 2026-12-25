/* FILE 2 ONLY | include > caterpillar_chase_f2.h */
#ifndef CATERPILLAR_CHASE_F2_H
#define CATERPILLAR_CHASE_F2_H

#include "common.h"
#include "thing.h"
#include "actor_f2.h"
#include "actord.h"
#include "thanatos_door.h"  /* Actor_AdvanceMotionTracks as an int */

/* The caterpillar's own values, at the end of an enemy, as the chase uses them. */
typedef struct {
    u8 unk0[0xD1C];
    f32 spinSlowdown;       /* 0xD1C: added to its turn each frame while it comes to rest */
    u8 unkD20[0xD6C - 0xD20];
    u16 turnStep;           /* 0xD6C: how far it turns a frame */
    u8 unkD6E[0xD74 - 0xD6E];
    s16 framesChasing;      /* 0xD74: how long it has gone after its target */
    u8 unkD76[0xD84 - 0xD76];
    u8 wasBlocked;          /* 0xD84: a wall was between it and its target last frame */
} ChaseState;

/* The caterpillar's model, for the place of its head. */
typedef struct {
    u8 unk0[0x870];
    Mat44 *head;            /* 0x870 */
} ChaseModelBones;

extern u8 gFrameStep;
extern Thing *gCaterpillarTarget;     /* its target */
extern s8 D_24B1DC;         /* its route's group */
extern f32 D_24B1EC;        /* how far its goal is: x */
extern f32 D_24B1E8;        /* z */
extern f32 gCaterpillarGoalDistance;        /* both */
extern s16 gCaterpillarWaits[4];
extern s16 gCaterpillarChaseMotion[];

void Caterpillar_SetMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 Caterpillar_WaitIfNotRoomOwner();
s32 Caterpillar_ChooseMoveFromTable2(ActorF2 *a);
s32 Caterpillar_ShouldDropTarget(ActorF2 *a);
s32 Caterpillar_IsPlayerNearAfterFrame(ActorF2 *a, f32 frame);
s32 Caterpillar_CanKeepTarget(ActorF2 *a);
s32 Caterpillar_IsPathBlocked();
void Caterpillar_ChooseNextF2(ActorF2 *a, s32 x);
s32 Enemy_GetSideInView(ActorF2 *a, ActorF2 *p, s32 mask, s32 id, f32 range);
s32 Enemy_IsInView(Actor *t, f32 *to, u32 range);
s32 Enemy_GetViewSide(ActorD *a, f32 *from, f32 *to, u32 range);
s16 Enemy_TurnTowardPosF2(Thing *t, void *goal, s16 step, u16 view, s8 b);
s8 Nav_NeighbourToward(f32 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
s8 resolve_actor_route_goal(u8 *o, s32 unused, f32 *out, f32 *a, f32 *b);
void Actor_ClearTrackRestartMarks(Actor *o);
void or_primary_motion_track_flags_82(DrawObjFull *o);
void Sound_StartFromBank();
f32 Math_SafeSqrt(f32 x);

#endif
