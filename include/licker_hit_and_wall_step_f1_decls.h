/* FILE 1 ONLY | include > licker_hit_and_wall_step_f1_decls.h */
#ifndef LICKER_HIT_AND_WALL_STEP_F1_DECLS_H
#define LICKER_HIT_AND_WALL_STEP_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_enemies_licker_types.h"
#include "pose_anchor_tasks.h"



extern void (*gHitEffects[])(Thing *, s32);
extern u8 D_0023AC30[8];
void *Enemy_FindAttacker(Thing *t);
void request_spatial_actor_sound_bank12();
void Player_ClearFrameCounterD2C(DrawObjFull *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
void Log_NoteHelpfulHit(DrawObjFull *o);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
#endif
