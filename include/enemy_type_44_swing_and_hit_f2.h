/* FILE 2 ONLY | include > enemy_type_44_swing_and_hit_f2.h */
#ifndef ENEMY_TYPE_44_SWING_AND_HIT_F2_H
#define ENEMY_TYPE_44_SWING_AND_HIT_F2_H

#include "enemy_type_44_spot_and_turn_f2.h"
#include "game.h"
#include "enemy_type_44_work_f2.h"
#include "common.h"

extern u32 gCharacterCount;
extern void (*gHitEffects[])();
extern EnemyRowByte D_00760670[];
extern u8 gFrameStep;
extern u8 D_24A5F8[8];

s32 get_first_room_owner();
u8 Char_IsOutOfGame();
f32 Enemy_GetPlayerDistance();
void Attack_StartFromList();
void *Enemy_FindAttacker();
f32 Enemy44_HurtFirstPart();
void Enemy44_StartGlowChange();
void Enemy44_StartTrackMotion(DrawObjFull *o, s32 motion, u16 track, f32 start);
u16 random_number(s32 n);
void request_spatial_actor_sound_bank12();
void Knockback_StartRandomPair();
s32 Enemy_ApplyHitDamage();
s32 Enemy44_HurtSecondPart(ActorF2 *a, s32 all, s16 n);
void Player_ClearFrameCounterD2C();
void Log_NoteHelpfulHit();

void Enemy44_SwingSideArms(ActorF2 *o);
u8 Enemy44_TakeHit(ActorF2 *o);

#endif
