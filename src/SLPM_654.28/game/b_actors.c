/* GAME.BIN: actor motion ends: tick the animation tracks, then hand over to the next state. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void Char_SaveStart(Thing *t);
void serialize_actor_state_message_candidate(Thing *t, s32 n);

void finish_destination_motion_on_track_result_one(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

void finish_probe_interaction_motion_on_result_one(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

void complete_region_motion_36_then_route_authority(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

void finish_motion_6d_set_stop_bit_and_route_session_default(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        FIELD(t, u8, 0x115) |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

void tick_motion_73_at_one_and_half_then_set_stop_bit_and_initial_authority_route(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        FIELD(t, u8, 0x115) |= 1;
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
    }
}

void finish_motion_73_at_one_and_half_set_stop_bit_and_route_session_default(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        FIELD(t, u8, 0x115) |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

void advance_actor_completion_to_next_phase_and_motion_zero_candidate(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        func_00678E60(t, 0, 0);
    }
}

void enter_primary_one_secondary12_save_transform_and_publish_selector_three(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x12;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t);
    serialize_actor_state_message_candidate(t, 3);
}

void enter_primary_three_secondary13_save_transform_and_publish_selector_three(Thing *t) {
    t->act[0] = 3;
    t->act[1] = 0x13;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t);
    serialize_actor_state_message_candidate(t, 3);
}
