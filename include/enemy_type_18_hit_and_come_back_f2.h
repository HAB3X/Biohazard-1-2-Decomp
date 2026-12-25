/* FILE 2 ONLY | include > enemy_type_18_hit_and_come_back_f2.h */
#ifndef ENEMY_TYPE_18_HIT_AND_COME_BACK_F2_H
#define ENEMY_TYPE_18_HIT_AND_COME_BACK_F2_H

#include "common.h"
#include "enemy_type_16_and_18_steps_f2.h"

typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) TintQ;

/* A spot where one comes back: where it comes in and where it lands. */
typedef struct {
    u16 unk0;
    u16 yaw;            /* 0x02 */
    s32 at[3];          /* 0x04 */
} RespawnSpot;

extern u8 gFrameStep;
extern f32 D_0024928C;
extern f32 D_00249258;
extern TintQ D_007200E0;
extern EnemyRowByte gEnemySetsStartDelay[];
extern f32 D_0024929C;
extern Vec3 D_00720228;
extern EnemyRowByte gEnemySetsDead[];
extern EnemyRowByte D_0071A05A[];
extern u8 D_249CF0[2];

void Actor_ChangeMotion(ActorF2 *a, s32 motion, f32 start);
void hand_actor_over_to_target();
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint();
void Vec3_Add();
s32 Enemy18_FallAndLand();
s16 Geom_HeadingTo();
s16 S16_ClampAbs(s16 v, s16 lim);
s8 Enemy_GoToNearestItem();
void or_primary_motion_track_flags_82();
void start_motion_on_all_tracks_set_two(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Sound_StartFromBank();
s32 Motion_PassesFrame(DrawObjFull *, u8, f32, f32);
void request_spatial_actor_sound_bank12();
s32 Enemy_HasTouchedCharacter();
void func_00653F50();
void Effect_StartScaledAndTinted(s32 id, Mat44 *m, f32 *ofs, s16 life, f32 scale, f32 *tint);
s32 Enemy_ApplyHitDamage();
void Knockback_StartRandomPair();
s32 get_first_room_owner();
void Enemy_UpdatePlayerInterest(Thing *, f32, s32, f32, s32);
void Enemy_ChangeShape(ActorF2 *o, u8 shape);
u8 *Epp_LookUpRespawnPoint();
void Enemy_ForgetTargets();
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step);
s32 Enemy18_PlaceOnTarget();
s8 func_0065A490();
u8 Player_MashReductionThisFrame();
void func_0065A050(Thing *, f32, f32);

u8 Enemy18_TakeHitSecondKind(ActorF2 *o, ActorF2 *by);
void Enemy18_StepJumpToNearItem(ActorF2 *o);
void Enemy18_StepFallOutInTurn(ActorF2 *o);
void Enemy18_StepComeBackIn(ActorF2 *o);
void Enemy18_StepClingToTarget(ActorF2 *o);

#endif
