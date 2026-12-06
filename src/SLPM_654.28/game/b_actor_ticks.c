/* GAME.BIN (File 1 only): paired clip and turn clip ticks, motion 36 plays and the paired exit offset */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern f32 D_006F4DC0[][3];

s16 S16_ClampAbs(s16 v, s16 lim);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
void emit_type_one_visual_effect_at_variant_model_node_plus_rotated_forward_offset(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);

typedef struct {
    u8 pad[0x10];
    s16 mark;
} MarkView;

extern Vec3 D_006E5480;
extern Vec3 D_006E54E0;
extern f32 D_00239E18;

void flvecRotY(f32 angle, f32 *dst, f32 *src);
void func_00678E60(Thing *t, s32 motion, s8 mode);

typedef struct {
    u8 pad[0xB98];
    u8 slot;
} SlotView;

extern u8 D_00386310[];

void func_00679370(Thing *t, s32 motion, s8 mode);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(Thing *t);

extern f32 D_006F4DC8[][3];

s32 Thing_TakeCandidateTarget(Thing *t);
void request_spatial_actor_sound_in_bank_twelve_candidate(Thing *t, s32 sound, s32 a);

void tick_positive_turn_clip_apply_bounded_yaw_and_reselect_on_direction_exit(Thing *t) {
    u8 profile = FIELD(t, u8, 0xBA1);
    s32 step;
    s16 turn;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    } else {
        if (FIELD(t, u8, 0xC37) != 0) {
            step = FIELD(t, s16, 0xBDA);
        } else {
            turn = FIELD(t, s16, 0xBDA);
            step = turn / 2;
        }
        t->rot[1] += S16_ClampAbs(FIELD(t, s16, 0xBD8), step);
        if (FIELD(t, s8, 0xD45) != 1) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

void tick_negative_turn_clip_apply_bounded_yaw_and_reselect_on_direction_exit(Thing *t) {
    u8 profile = FIELD(t, u8, 0xBA1);
    s32 step;
    s16 turn;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    } else {
        if (FIELD(t, u8, 0xC37) != 0) {
            step = FIELD(t, s16, 0xBDA);
        } else {
            turn = FIELD(t, s16, 0xBDA);
            step = turn / 2;
        }
        t->rot[1] += S16_ClampAbs(FIELD(t, s16, 0xBD8), step);
        if (FIELD(t, s8, 0xD45) != -1) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

void finish_first_paired_clip_or_apply_once_frame_threshold_health_reduction_and_effect(Thing *t) {
    MarkView *v = (MarkView *)t;

    FIELD(t, u16, 0x54A) &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (v->mark != 0 && !(t->layers[0].unk0 < (f32)v->mark)) {
        v->mark = 0;
        t->hp -= 0x1F4;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        emit_type_one_visual_effect_at_variant_model_node_plus_rotated_forward_offset(t);
    }
}

void tick_motion_b_until_timer_flag_or_zero_direction_reselection(Thing *t) {
    u8 profile = FIELD(t, u8, 0xBA1);
    s32 step;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else {
        if (FIELD(t, s32, 0xC94) & 0x800) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xC86));
            return;
        }
        if (FIELD(t, s8, 0xD45) == 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    }
}

void finish_second_paired_clip_or_apply_once_frame_threshold_health_reduction_and_effect(Thing *t) {
    MarkView *v = (MarkView *)t;

    FIELD(t, u16, 0x54A) &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (v->mark != 0 && !(t->layers[0].unk0 < (f32)v->mark)) {
        v->mark = 0;
        t->hp -= 0x1F4;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        emit_type_one_visual_effect_at_variant_model_node_plus_rotated_forward_offset(t);
    }
}

void tick_motion_d_until_timer_flag_or_zero_direction_reselection(Thing *t) {
    u8 profile = FIELD(t, u8, 0xBA1);
    s32 step;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else {
        if (FIELD(t, s32, 0xC94) & 0x800) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xC86));
            return;
        }
        if (FIELD(t, s8, 0xD45) == 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    }
}

void maintain_first_paired_exit_offset_until_result_one_then_motion_52(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_006E5480;

    flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        func_00678E60(t, 0x52, 0);
    }
}

void maintain_second_paired_exit_offset_until_result_one_then_motion_52(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_006E54E0;

    flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        func_00678E60(t, 0x52, 0);
    }
}

void play_motion_36_with_initial_held_tick_then_clear_pose_mode_and_return(Thing *t) {
    SlotView *v = (SlotView *)t;

    FIELD(t, s16, 0x54A) = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0xBA3) = 1;
        func_00679370(t, 0x36, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        D_00386310[v->slot] = 0xFF;
        FIELD(t, s16, 0xC2E) = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            FIELD(t, u8, 0xBA3) = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        } else if (FIELD(t, s8, 0xD45) != 0 && !(t->layers[0].unk0 <= 50.0f)) {
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}

void play_motion_36_with_zero_start_blend_then_clear_pose_mode_and_return(Thing *t) {
    SlotView *v = (SlotView *)t;

    FIELD(t, s16, 0x54A) = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0xBA3) = 1;
        func_00678E60(t, 0x36, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        D_00386310[v->slot] = 0xFF;
        FIELD(t, s16, 0xC2E) = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            FIELD(t, u8, 0xBA3) = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        } else if (FIELD(t, s8, 0xD45) != 0 && !(t->layers[0].unk0 <= 50.0f)) {
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}

void tick_profile_reaction_then_route_or_admit_related_target_and_select_action_two_variant(Thing *t) {
    u8 profile = FIELD(t, u8, 0xBA1);

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[profile][0]) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (FIELD(t, u8, 0xB1E) == 1 && Thing_TakeCandidateTarget(t) != 0) {
        request_spatial_actor_sound_in_bank_twelve_candidate(t, 0xE, 0);
        if (FIELD(t, u8, 0xB1F) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0);
            return;
        }
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 1);
    }
}

void finish_half_turn_reaction_at_profile_third_rate_or_related_target_action(Thing *t) {
    u8 profile = FIELD(t, u8, 0xBA1);

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[profile][0]) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (FIELD(t, u8, 0xB1E) == 1 && Thing_TakeCandidateTarget(t) != 0) {
        request_spatial_actor_sound_in_bank_twelve_candidate(t, 0xE, 0);
        if (FIELD(t, u8, 0xB1F) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0);
            return;
        }
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 1);
    }
}
