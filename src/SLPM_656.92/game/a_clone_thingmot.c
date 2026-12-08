/* GAME.BIN, File 2 only: functions that File 1 has once, in src/shared/game/thingmot.c, and File 2 has again at other addresses
   under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
extern u8 D_0023BF7C;           /* frames per game frame (1, or 2 at 30 fps) */
extern void (*D_006E57A0[])(Thing *t);
extern void (*D_006E5770[])(Thing *t);
extern void (*D_006E5740[])(Thing *t);
extern void (*D_0023B078[2])(Thing *t);
s32 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 select_actor_surface_variant_transition_from_target_geometry_candidate(Thing *t);
s32 refresh_related_target_and_resource_choice_then_return_either_success_candidate(Thing *t);
s32 test_related_actor_flag_admission_then_apply_request_8000_value_hundred(Thing *t);
s32 decide_room_resource_action_from_owner_peer_presence_and_candidate_rooms(Thing *t);
s32 interpose_actor_61c3e0_scene_two_room23_mask_action_candidate(Thing *t);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s8 select_actor_61c3e0_target_classification_action_candidate(Thing *t);
void reset_actor_family_to_primary_one_with_random_idle_choice_candidate(Thing *t);
void func_0057D780(Thing *t);
void initialize_related_actor_transition_counter_or_random_variant_candidate(Thing *t);
void choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(Thing *t);
void func_0059F200(Thing *t);
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(Thing *t);
void func_005B7E40(Thing *t);
void pick_random_step(Thing *t);
void func_005DD730(Thing *t);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
void func_005F0900(Thing *t);
/* Starts action act, step step on t (the old pair kept in unkBE8), and picks the motion change
   that suits it. */
void func_006782F0(Thing *t);
void func_00679510(Thing *t);
void func_006BBBD0(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);   /* > 0: the motion has ended */
void publish_shared_actor_message_after_owner_admission_candidate(Thing *t);
s32 test_registry_kind_two_actor_id_owned_locally(Thing *t);
void func_00629340(Thing *t);
void clear_actor_60f710_timers_and_seed_primary_one_secondary_countdowns_candidate(Thing *t);
void func_00665240(Thing *t);
s32 func_00665360(Thing *t);
void func_005A32B0(Thing *t);
s32 func_005E43C0(Thing *t);
void or_primary_animation_track_flags_82(Thing *t);
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(Thing *t);
s32 map_interaction_response_code_to_actor_approach_attack_or_base_state(Thing *t);
void func_006C44D0(Thing *t);
void func_006C45B0(Thing *t);
void reset_actor_5fa_state_counters_and_seed_primary_one_wait_candidate(Thing *t);
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
void initialize_variant_e_transition_counters_candidate(Thing *t);
void accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(Thing *t);
s32 test_current_session_mode_equals_one_candidate(Thing *t);
void initialize_actor_6d_action_wait_timers_and_random_phase_candidate(Thing *t);
void func_006D3A80(Thing *t);
void func_006050D0(Thing *t);
void select_actor_state_five_pattern_and_random_route_hold(Thing *t);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);
s32 select_scene_probe_approach_or_near_state_from_latched_index_and_xz_distance(Thing *t);
s32 test_actor_region_sound_selector_low_byte_not_one_candidate(Thing *t);
u8 select_nearest_same_room_flagged_actor_priority_target_candidate(Thing *t);
void choose_related_actor_followup_from_counter_and_target_geometry_candidate(Thing *t);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void func_006CCC80(Thing *t);
void func_0057CB50(Thing *t, s16 motion, f32 start, f32 blend);
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
void choose_actor_60bd20_target_approach_or_contact_state_candidate(Thing *t);
#pragma push
#pragma opt_common_subs off
#pragma pop

void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(Thing *t, s32 motion, f32 start);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(Thing *t, s32 motion);

/* Starts motion from frame start: blend -6 for 0x15-0x17, 10 for a walking enemy's ordinary
   changes; the same motion just runs on. */
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (motion == 0x15 || motion == 0x16 || motion == 0x17) {
            blend = -6.0f;
        } else if (t->act[0] == 1 && cur != 8 && cur != 9 && cur != 0xE && cur != 0xF && cur != 0x10 && cur != 0x11 &&
                   cur != 0x26 && cur != 0x13) {
            blend = 10.0f;
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Starts motion from frame start, blending over 10 frames in action 1; the same motion just
   runs on. */
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1) {
            blend = 10.0f;
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Starts motion: blend 10 (0 when idle, 5 for action 1) per game frame; the same motion just
   runs on. */
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)(u32)D_0023BF7C;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            blend = 5.0f * (f32)(u32)D_0023BF7C;
        }
        func_0057CB50(t, motion, 0.0f, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}
