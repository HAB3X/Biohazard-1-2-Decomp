/* GAME.BIN (File 1 only) */

#include "common.h"
#include "ver.h"
#include "thing.h"

void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    f32 v[4];
} Quad;
extern Quad **D_006F4CE8[];
extern f32 D_00239E78;
void func_006050D0(Thing *t);
void select_actor_6ce_primary_one_variant_secondary_candidate(Thing *t);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);

void reset_actor_6ce_route_shape_and_variant_color_defaults_candidate(Thing *t) {
    Quad *q;

    func_006050D0(t);
    select_actor_6ce_primary_one_variant_secondary_candidate(t);
    FIELD(t, s32, 0x1A8) = *(s32 *)0x23B0B8;
    FIELD(t, s32, 0x1D8) = *(s32 *)0x23B0C0;
    q = D_006F4CE8[0][t->unk4];
    FIELD(t, Quad, 0xC70) = *q;
    FIELD(t, Quad, 0x1AC) = FIELD(t, Quad, 0xC70);
    FIELD(t, Quad, 0x1BC) = FIELD(t, Quad, 0x1AC);
}

typedef struct {
    u8 pad[0xC40];
    f32 speed;
    u8 padC44[0xD45 - 0xC44];
    s8 flag;
} DecelView;

void decelerate_motion_and_admit_action_before_cycle_or_direction_exit(Thing *t) {
    DecelView *d = (DecelView *)t;
    f32 v;
    s16 n;

    v = d->speed - D_00239E78;
    d->speed = v;
    if (v <= 1.0f) {
        d->speed = 1.0f;
    }
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        if (tick_actor_animation_tracks_candidate(t, d->speed) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n <= 0) {
                route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            }
        } else if (d->flag != 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

void initialize_actor_6c_command_phase_and_rearm_on_fcc_zero_candidate(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 step);

void admit_actor_6c_command_sequence_in_selected_scenario_and_record_ids_candidate(Thing *t) {
    u16 scenario;
    u16 id;

    scenario = *(u16 *)0x3065AA;
    switch (scenario) {
    case 1:
        initialize_actor_6c_command_phase_and_rearm_on_fcc_zero_candidate(t);
        break;
    case 2:
        initialize_actor_6c_command_phase_and_rearm_on_fcc_zero_candidate(t);
        break;
    case 28:
        initialize_actor_6c_command_phase_and_rearm_on_fcc_zero_candidate(t);
        break;
    case 35:
        id = FIELD(t, u16, 0xBB4);
        if (id == 0x84 || id == 0x26) {
            initialize_actor_6c_command_phase_and_rearm_on_fcc_zero_candidate(t);
        }
        break;
    }
}

void tick_patrol_entry_then_motion_result_or_direction_transition(Thing *t) {
    s8 dir;

    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, FIELD(t, s8, 0xB9D));
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), FIELD(t, s16, 0xBDA));
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2]++;
        func_00678E60(t, FIELD(t, s16, 0xD62), 0);
        activate_actor_animation_track_banks(t);
        return;
    }
    dir = FIELD(t, s8, 0xD45);
    if (dir == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 2);
    } else if (dir == -1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 3);
    }
}
