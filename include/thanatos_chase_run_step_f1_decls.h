/* FILE 1 ONLY | include > thanatos_chase_run_step_f1_decls.h */
#ifndef THANATOS_CHASE_RUN_STEP_F1_DECLS_H
#define THANATOS_CHASE_RUN_STEP_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "thanatos_record.h"

extern u8 D_0023B2D0[8];        /* the attack it plans as it starts to run, picked at random: 1, 2 or 3 */
extern s16 D_00707EA6[];        /* the ids of its motions: [0] its walk, [3] its run */
extern s16 gSharedLoopCounter;
extern DrawObjFull gPlayers[];
extern Thing *gThanatosTarget;
extern u8 gFrameStep;
extern f32 gThanatosDx;
extern f32 gThanatosDz;
u16 random_number(s32 n);
s32 Enemy_IsInView(Actor *t, f32 *to, u32 range);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Actor_ClearTrackRestartMarks(Actor *o);
void or_primary_motion_track_flags_82(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s8 Enemy_NoticesIfRunHere(Thing *t, void *p, s32 a, s32 b, f32 c);
s32 Thanatos_ShouldLeaveForTarget(Thing *t);
s32 filter_kind_by_distance(Thing *t, s32 kind);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 se, s32 unused);
void Thanatos_ChooseNext(Thing *t);
s32 Thanatos_IsPathToTargetBlocked(Thing *t, u8 kind);
f32 Math_SafeSqrt(f32 x);
s8 Nav_NextPointInSight(Thing *t, s32 slot, f32 *out, f32 *a, f32 *b);
s16 Enemy_TurnTowardPos(Thing *t, void *pos, s32 a, u16 view,
                                                                                 s8 frames);
#endif
