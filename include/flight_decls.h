#ifndef FLIGHT_DECLS_H
#define FLIGHT_DECLS_H

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "enemy_type30.h"
#include "thing.h"

extern void *D_0023AC38[];
extern void *D_0023AC3C[];
extern ThingVec4 *D_0023AC40[];
extern u8 gEnemySetTimer[];
extern Vec3 D_006DAD50;
extern f32 D_00239E14;
extern f32 kTwoPi;
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void flvecRotY(f32 *v, f32 angle);
void Enemy_ForgetTargets(Thing *t);
void Enemy30_SetStepTimers(Thing *t);
f32 read_category_resource_float_at_bba_index(Thing *t);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion);
void initialize_variant_f_vertical_flight_count_from_height_candidate_005DDCD0(Thing *t, f32 h, f32 v);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);
s8 tick_actor_animation_tracks_candidate(Enemy *t, f32 speed);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(Thing *t, s32 act, s32 step);
extern Vec3 D_006DADC0;
void attach_contact_descriptor_from_three_banks_to_owner_packet(Enemy *t, u8 id, s32 mode);
s32 Enemy_HasTouchedCharacter(Thing *t);
extern Vec3 D_006DADA0;
extern Vec3 D_006DADB0;
void activate_actor_animation_track_banks(Enemy *t);
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(Enemy *t);
u8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(Enemy *t);
extern Enemy *gEnemyList;
f32 flvecCalcDistance(const f32 *a, const f32 *b);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *v, f32 scale);
void flvecApplyMat33(f32 *out, f32 *v, f32 *m);
void flvecApplyMat33_2(f32 *v, f32 *m);
void flvecNormalize(f32 *v);
f32 flArcTan2(f32 y, f32 x);
s32 Enemy_GetBearingToPlayer(Enemy *t, s8 player);
extern void (*gHitEffects[])(Enemy *, u8);
void *Enemy_FindAttacker(Thing *t);
void request_spatial_actor_sound_bank12(Enemy *t, s32 sound, s32 a);
void clear_class_zero_actor_d2c_word_candidate(void *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim);
void Knockback_StartRandomPair(u8 *args, void *slots);

#endif
