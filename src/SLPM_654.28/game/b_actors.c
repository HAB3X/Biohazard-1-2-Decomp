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
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
void activate_actor_animation_track_banks(Thing *t);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);

/* When the actor's animation reaches its end, hands the actor on to its next action. */
void finish_destination_motion(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

/* When the actor's animation reaches its end, hands the actor on to its next action. */
void finish_probe_interaction_motion(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

/* When motion 0x36's animation reaches its end, hands the actor on to its next action. */
void complete_region_motion_36(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

/* When the animation reaches its end, sets the actor's stop bit and picks its next action for the session mode. */
void finish_motion_6d_set_stop_bit(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->parts[33] |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and restores its start state. */
void tick_motion_73_at_one_and_half(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
    }
}

/* When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and picks its next action for
   the session mode. */
void finish_motion_73_at_one(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* When the animation reaches its end, moves the actor to the next phase and starts motion 0. */
void advance_actor_completion_to_next_phase(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        func_00678E60(t, 0, 0);
    }
}

/* Puts the actor in action 1, substate 0x12, saves its start state and publishes the change. */
void enter_primary_one_secondary12_save(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x12;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t);
    serialize_actor_state_message_candidate(t, 3);
}

/* Puts the actor in action 3, substate 0x13, saves its start state and publishes the change. */
void enter_primary_three_secondary13_save(Thing *t) {
    t->act[0] = 3;
    t->act[1] = 0x13;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t);
    serialize_actor_state_message_candidate(t, 3);
}

typedef struct {
    u8 pad0[0xC44];
    f32 goal[3];
} GoalView;

/* Probes ahead while the animation is in its second state; on a probe miss starts motion 0x59, otherwise walks five
   units toward the stored goal until within 40 units of it. */
void tick_motion_58_probe_state_and_move_five_units_toward_goal(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    f32 off[3];
    f32 dx;
    f32 dz;
    s16 yaw;

    if (tick_actor_animation_tracks_candidate(t, 1.0f) != 2 || test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 ||
        select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        off[0] = 0.0f;
        off[1] = 110.0f;
        off[2] = 150.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off, t->rot[1], hit, normal) != 1) {
            t->act[2]++;
            t->parts[33] |= 1;
            func_00678E60(t, 0x59, 0);
            activate_actor_animation_track_banks(t);
        } else {
            dx = ((GoalView *)t)->goal[0] - t->pos[0];
            dz = ((GoalView *)t)->goal[2] - t->pos[2];
            if (!(func_00341860(dx * dx + dz * dz) < 40.0f)) {
                yaw = func_00346C50(t->pos, ((GoalView *)t)->goal);
                t->pos[0] = t->pos[0] + 5.0f * func_003400C0(yaw);
                t->pos[2] = t->pos[2] + 5.0f * func_00340100(yaw);
            }
        }
    }
}
