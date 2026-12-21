#ifndef QUEEN_LEECH_ACTIONS_H
#define QUEEN_LEECH_ACTIONS_H

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "queen_leech.h"
#include "thing.h"

extern DrawObjFull *D_0023BF8C;
extern u8 D_0023BF90;
extern u8 D_006FB900[][8];
extern u8 D_0023AFD8[];
extern u8 D_0023AFE0[8];
extern s16 D_0023AFF0[4];
extern DrawObjFull gPlayers[];
void Shot_Create(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 variant);
s32 Char2_IsInMotion41(DrawObjFull *o);
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void QueenLeech_StartMotion(Enemy *t, s32 motion, u32 blend, s32 unused, f32 start);
void QueenLeech_ChooseNext(Thing *t, s32 mode);
void QueenLeech_PickRandomAction(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Enemy *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 gate_related_actor_admission_by_room_owner_authority_candidate(
    f32 range, Enemy *t, DrawObjFull *target, s32 b, s32 c);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
extern DrawObjFull *D_0023BF88;
extern void (*gHitEffects[])(Enemy *, u8);
void *Enemy_FindAttacker(Thing *t);
s32 classify_substate_eighty_bcd_modes_into_one_two_three_candidate(DrawObjFull *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void Player_CountHit(DrawObjFull *o);
void QueenLeech_ClearHitKind(Thing *t);
s32 Enemy_AddKnockDown(Thing *t);
extern u8 D_0023AFE8[8];
s8 tick_actor_animation_tracks_candidate(Enemy *t, f32 speed);
u16 random_number(s32 n);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void *memset(void *p, s32 c, u32 n);
void activate_actor_animation_track_banks(Enemy *t);
s32 QueenLeech_FindPlayerWithin(Thing *t, f32 limit);
extern s16 D_0023BF94;
extern Enemy *D_0023BF98;
extern void *D_0023AFF8[];
extern void *D_0023B000[];
extern void *D_24A000[];
void set_push_wall(s8 kind, Enemy **actor);
f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void Enemy_DecayKnockDown(Thing *t);
void Enemy_ApplyMotionMovement(Enemy *t);
void request_spatial_actor_sound_bank12(Enemy *t, s32 sound, s32 a);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void apply_three_signed_angles_to_selected_model_node_matrix40(Enemy *t, u8 node, s16 *ang);
void Enemy_RunHitReaction(Thing *t, s32 a);
void func_005457D0(s32 kind, s32 flag);
void clear_push_wall(s8 kind);
void Effect_SpawnSurfaceEffectOnFloor(f32 *pos, f32 *scale, s32 kind);
s32 Enemy_TickEverySecond(Thing *t);

#endif
