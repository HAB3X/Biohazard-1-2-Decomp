/* FILE 1 ONLY | include > thanatos_walk_steps_f1_decls.h */
#ifndef THANATOS_WALK_STEPS_F1_DECLS_H
#define THANATOS_WALK_STEPS_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[ENM(0xC44)];
    Vec3 goal;              /* 0xC44 */
    u8 padC50[0xD14 - 0xC50];
    Vec3 home;              /* 0xD14 */
    u8 padD20[0xD4C - 0xD20];
    s16 homeYaw;            /* 0xD4C */
} HomeView;

extern s16 D_0023B2F8[4];
extern u8 gFrameStep;
s32 Enemy_PickTarget(Thing *t, s32 range);
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
void or_primary_motion_track_flags_82(DrawObjFull *o);
extern s16 D_00707EA6[];
extern s16 gSharedLoopCounter;
extern Thing *gThanatosTarget;
extern f32 gThanatosDx;
extern f32 gThanatosDz;
extern f32 gThanatosDistance;
extern DrawObjFull gPlayers[];
u16 random_number(s32 n);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
void Thanatos_ChooseNext(Thing *t);
s32 Enemy_IsInView(Actor *t, f32 *to, u32 range);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s8 Enemy_NoticesIfRunHere(Thing *t, void *p, s32 a, s32 b, f32 c);
f32 Math_SafeSqrt(f32 x);
u8 Thanatos_IsRouteSetToSavedPlace(Thing *t);
void func_006C0840(Thing *t);
void Actor_ClearTrackRestartMarks(Actor *o);
s32 Thanatos_SlideToSpot(Thing *t, Vec3 *dst, s32 targetYaw, s32 dur);
s16 Enemy_TurnTowardPos(Thing *t, void *pos, s32 a, u16 view, s8 frames);
#endif
