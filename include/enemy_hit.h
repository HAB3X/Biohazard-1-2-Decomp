/* BOTH GAMES | include > enemy_hit.h */
#ifndef ENEMY_HIT_H
#define ENEMY_HIT_H

#include "common.h"
#include "object.h"
#include "thing.h"

typedef struct Knock Knock;

extern void (*gHitEffects[])(Thing *t, u8 enemyType);
extern EnemySet gEnemySets[];

void Enemy_ShowHitEffect(Thing *t, u8 enemyType);
void Enemy_NoHitEffect(Thing *t, u8 enemyType);
void Effect_SpawnContactByKind();

u16 Enemy_GetPlayerAngleFromFacing(Thing *t, s8 p);
void *Enemy_FindAttacker(Thing *t);
void Player_ClearFrameCounterD2C(DrawObjFull *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim);
void Log_NoteHelpfulHit(DrawObjFull *o);
void Knockback_StartRandomPair(u8 *args, Knock *ks);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();

#endif
