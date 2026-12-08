/* GAME.BIN (File 1 only): route walk, interaction status and motion a completions */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    f32 speed;
    u8 pad[8];
} ThingSpeed;

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0x3];
    s16 timer;
    s16 mark;
} WalkView;

extern ThingSpeed D_006F4DC0[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s32 func_00679460(Thing *t, s32 a);
void func_00678E60(Thing *t, s32 motion, s8 mode);

typedef struct {
    u8 pad0[1];
    s8 mode;
    u8 pad2[8];
    u8 step;
    u8 padB[3];
    s16 timer;
    u8 pad10[0x553 - 0x10];
    s8 flag553;
    u8 pad554[0xB98 - 0x554];
    u8 slot;
} StatusView;

extern u8 D_0071A054[];
extern u8 D_0071A06E[];
extern s16 D_006E56E0[];

s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
void activate_actor_animation_track_banks(Thing *t);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 first);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 a);

extern u8 D_0071A069[];

void func_00679370(Thing *t, s32 motion, s8 mode);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(Thing *t);

typedef struct {
    u8 pad0[1];
    s8 mode;
    u8 pad2[2];
    u8 kind;
    u8 pad5[5];
    u8 step;
    u8 padB[3];
    s16 timer;
    u8 pad10[0xB98 - 0x10];
    u8 slot;
} FourView;

/* Turns the actor toward its route goal while it walks; routes it on when its wait ends and may start another
   motion. */
void tick_route_walk_goal_turn_timer(Thing *t) {
    WalkView *v = (WalkView *)t;
    s16 n;
    s32 r;

    n = v->timer - 1;
    v->timer = n;
    if (n < 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
    } else {
        refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, FIELD(t, s8, 0xB9D));
        turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), t->unkBDA);
        if (t->unkC94 & 0x800) {
            v->step++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
        } else {
            if (t->unkD45 == 1) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 2);
            } else if (t->unkD45 == -1) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 3);
            } else if (v->timer == v->mark) {
                r = func_00679460(t, 1);
                if (r != 0) {
                    v->step = 3;
                    func_00678E60(t, r + 5, 0);
                }
            }
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Moves the actor to a waiting or result step by the state of its interaction slot. */
void route_actor_interaction_status(Thing *t) {
    StatusView *v = (StatusView *)t;

    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[v->slot * 0x60])) {
    case 1:
    case 6:
        v->step = 1;
        v->flag553 = 1;
        FIELD(t, s8, 0xD7A) = 1;
        v->timer = D_006E56E0[*(s16 *)(D_0071A06E + v->slot * 0x60)];
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, D_0071A054[v->slot * 0x60]);
        break;
    case 4:
        v->step = 3;
        FIELD(t, s8, 0xD7A) = 1;
        v->timer = 0x1E;
        select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
        break;
    case 5:
        break;
    }
}

void advance_actor_four_motion_completions(Thing *t) {
    FourView *v = (FourView *)t;
    s16 n;

    FIELD(t, s16, 0x54A) = 5;
    FIELD(t, s8, 0xBA5) = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (v->step) {
    case 0:
        v->step++;
        v->mode = 1;
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        v->timer = 4;
        func_00679370(t, 0xA, 0);
        activate_actor_animation_track_banks(t);
        if (v->kind == 1) {
            FIELD(t, s8, 0xD58) = 0;
            D_0071A069[v->slot * 0x60] = 0;
        }
        reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            n = v->timer - 1;
            v->timer = n;
            if (n <= 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
            }
        }
        break;
    }
}
