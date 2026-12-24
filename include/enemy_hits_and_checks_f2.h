/* FILE 2 ONLY | include > enemy_hits_and_checks_f2.h */
#ifndef ENEMY_HITS_AND_CHECKS_F2_H
#define ENEMY_HITS_AND_CHECKS_F2_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "actor_f2.h"
#include "player_head_look_f2.h"

/* The flags at the start of a weapon's row of gWeapons (0x44 bytes). */
typedef struct {
    s32 flags;
    u8 unk4[0x40];
} WeaponFlags;

/* By enemy set: whether it is dead, its health kept for the room, and the door it uses (rows of 0x60 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x5F];
} SetByte;

typedef struct {
    s16 hp;
    u8 unk2[0x5E];
} SetHp;

extern u8 gFrameStep;
extern WeaponFlags gWeapons[];
extern SetByte gEnemySetsDead[];
extern SetByte D_0071A054[];            /* the switch of the door the set's enemy uses */
extern SetHp D_0071A04C[];
extern SpeedRow gEnemySpeedsColumn1[];
extern s16 D_249748[4];                 /* pairs of pushes to choose from */
extern Character *D_0024B2C4;           /* the target of the enemy being run */
extern void (*gHitEffects[])(ActorF2 *o, s32 enemyKind);
extern void (*D_0074E938[])(ActorF2 *o);
extern void (*D_0074FF80[])(ActorF2 *o);

u16 random_number(s32 n);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
s32 get_first_room_owner(s32 room);
s32 Switch_GetStatus(s32 id);
s32 Enemy_IsInView();
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s8 notice_if_run_by_this_machine(Thing *t, void *p, s32 a, s32 b, f32 c);
s32 Enemy_ApplyHitDamage();
s32 Enemy_HasTouchedCharacter();
void *Enemy_FindAttacker();
u8 ItemActor_FindNearestToPos();
void Zombie_SetMotionBlend();
void Player_ClearFrameCounterD2C();
void Enemy_ResetKindBAndEDelays(void);
void Effect_SpawnAtFloorBelow(f32 *pos);
void Net_ReportHit();
void Knockback_StartRandomPair();
void Sound_StartFromBank();
void request_spatial_actor_sound_bank12();
void func_00551360(ActorF2 *o);
void func_00595390(s16 a, u8 b, f32 d, s16 c, s32 mode);
void func_005B29C0(ActorF2 *o, s32 a);
s32 func_00701F00();
void func_00701FE0(ActorF2 *o);
s32 func_00702300(ActorF2 *o);

s32 Enemy_TestViewAndHeadingA(ActorF2 *o);
s32 Enemy_TestViewAndHeadingB(ActorF2 *o);
void Actor_DieFromFlaggedWeapon(ActorF2 *o);
void Caterpillar_SpawnEffectWhenWeak(ActorF2 *o);
void Zombie_ChooseStepByDoorStatus(ActorF2 *o);
s32 Enemy_TakeHitAndMarkDead(ActorF2 *o);
void Enemy_StartDeathWithSounds(ActorF2 *o);
void Enemy_UpdateTouchSounds(ActorF2 *o);
void Enemy_RunWithTarget(ActorF2 *o);
s32 Enemy_ReactToHitAndRelease(ActorF2 *o);
void Enemy_ChooseTurnSide(ActorF2 *o);

#endif
