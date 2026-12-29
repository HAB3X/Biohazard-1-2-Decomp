/* FILE 2 ONLY | include > hit_sweep_f2.h */
#ifndef HIT_SWEEP_F2_H
#define HIT_SWEEP_F2_H

#include "common.h"
#include "hit_sweep_types.h"
#include "object.h"
#include "thing.h"

/* What File 2's sweeps of a swing or a shot use. */

extern HitTarget *gHitTargets[];     /* the targets of this frame */
extern u16 gHitTargetCount;              /* how many */
extern u8 gRuleBits[];
extern u8 D_2496E4[8];              /* by actor type: its HIT_TARGET_* bit (File 1's gTargetBitOfType) */

s32 Shot_MayHit(HitSweep *h, HitTarget *t);
f32 Hit_AddDamage(HitTarget *t, HitSweep *h, u8 *strength);
void Hit_RollReactionFlag();
void Hit_ChangeReaction3To9();
void Hit_RecordActorPair(void *target, void *packet);
f32 flAbs(f32 x);
s32 Math_PointTowardIfInReach(f32 *a, f32 *b, f32 *out, f32 r1, f32 r2);
s32 Hit_TestSegmentSphere(f32 radius, const f32 *a, const f32 *b, const f32 *center, f32 *out);
s32 Hit_FindPointOnBall(f32 r, const f32 *from, const f32 *to, const f32 *center, f32 *out, f32 margin);
s32 Hit_FindBallInCone(f32 radius, const f32 *center, const f32 *from, f32 *aim, f32 range, f32 width, f32 *out);
void Effect_LeaveTracedMark(f32 *pos, f32 *dir);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 get_session_mode_byte(void);
s32 Coll_GetPairKind();
f32 Weapon_RollBonus();
s16 Attack_CalcEnemyDamage(Thing *a, DrawObjFull *b, u8 *rec, u8 *out, f32 mult);
s16 Attack_CalcPlainDamage(Thing *a, DrawObjFull *b, u8 *rec, u8 *out, f32 mult);
s32 Hit_RollDamage();

#endif
