/* GAME.BIN (File 1 only): patrol ticks and status dispatch */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);

extern u8 D_0023BF7C;

void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);

/* Turns the actor toward its route goal while it walks and routes it on when its wait ends or it comes to a slope. */
void tick_patrol_loop_with_every_pass_timeout(Thing *t) {
    s16 n;

    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, FIELD(t, s8, 0xB9D));
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), t->unkBDA);
    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = t->unkE - 1;
    t->unkE = n;
    if (n <= 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        return;
    }
    if (t->unkC94 & 0x800) {
        t->act[2]++;
        return;
    }
    if (t->unkD45 == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 2);
    } else if (t->unkD45 == -1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 3);
    }
}

/* Ticks the actor's animation and, by the state of its interaction slot, starts a waiting or a result motion. */
void tick_motion_zero_and_reenter_bound_wait(Thing *t) {
    FIELD(t, s16, 0x54A) = 5;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(FIELD(t, u8, 0xAD0))) {
    case 0:
    case 5:
        break;
    case 1:
    case 6:
        FIELD(t, s8, 0xA) = 3;
        FIELD(t, s8, 0xD7A) = 1;
        t->unkE = 0x78 / D_0023BF7C;
        t->unk32 = 0xFF;
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 2:
    case 3:
    case 4:
        FIELD(t, s8, 0xA) = 6;
        func_00678E60(t, 0x57, 0);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Turns the actor toward its route goal while the patrol animation plays, then routes it on when it ends. */
void tick_patrol_recheck_clip_and_return(Thing *t) {
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, FIELD(t, s8, 0xB9D));
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), t->unkBDA);
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
            return;
        }
        FIELD(t, s8, 0xA) = 2;
        return;
    }
    if (t->unkD45 == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 2);
    } else if (t->unkD45 == -1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 3);
    }
}
