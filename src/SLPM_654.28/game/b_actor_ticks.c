/* GAME.BIN (File 1 only): paired clip and turn clip ticks, motion 36 plays and the paired exit offset */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern f32 D_006F4DC0[][3];

s16 S16_ClampAbs(s16 v, s16 lim);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
void emit_type_one_visual_effect(Thing *t);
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
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);

/* Ticks a turning animation and turns the actor by a limited step each frame, handing it on when the turn ends. */
void tick_positive_turn_clip_apply_bounded(Thing *t) {
    u8 profile = t->unkBA1;
    s32 step;
    s16 turn;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    } else {
        if (t->unkC37 != 0) {
            step = t->unkBDA;
        } else {
            turn = t->unkBDA;
            step = turn / 2;
        }
        t->rot[1] += S16_ClampAbs(t->unkBD8, step);
        if (t->unkD45 != 1) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* Ticks the opposite turning animation and turns the actor by a limited step each frame, handing it on when the
   turn ends. */
void tick_negative_turn_clip_apply_bounded(Thing *t) {
    u8 profile = t->unkBA1;
    s32 step;
    s16 turn;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    } else {
        if (t->unkC37 != 0) {
            step = t->unkBDA;
        } else {
            turn = t->unkBDA;
            step = turn / 2;
        }
        t->rot[1] += S16_ClampAbs(t->unkBD8, step);
        if (t->unkD45 != -1) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* Ticks the animation; at its mark takes 500 health off the actor (leaving at least 1) and shows an effect; moves
   on when it ends. */
void finish_first_paired_clip(Thing *t) {
    MarkView *v = (MarkView *)t;

    t->unk54A &= 0xFFDF;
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
        emit_type_one_visual_effect(t);
    }
}

/* Ticks motion 0xB and moves the actor on when its wait runs out or its turn flag is set. */
void tick_motion_b_until_timer_flag(Thing *t) {
    u8 profile = t->unkBA1;
    s32 step;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else {
        if (t->unkC94 & 0x800) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
            return;
        }
        if (t->unkD45 == 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    }
}

/* Ticks the animation; at its mark takes 500 health off the actor (leaving at least 1) and shows an effect; moves
   on when it ends. */
void finish_second_paired_clip(Thing *t) {
    MarkView *v = (MarkView *)t;

    t->unk54A &= 0xFFDF;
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
        emit_type_one_visual_effect(t);
    }
}

/* Ticks motion 0xD and moves the actor on when its wait runs out or its turn flag is set. */
void tick_motion_d_until_timer_flag(Thing *t) {
    u8 profile = t->unkBA1;
    s32 step;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else {
        if (t->unkC94 & 0x800) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
            return;
        }
        if (t->unkD45 == 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    }
}

/* Keeps the actor at a fixed offset from its partner, rotated by its facing, and at the end of its animation moves
   it to phase 6. */
void maintain_first_paired_exit_offset(Thing *t) {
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

/* Keeps the actor at a second fixed offset from its partner, rotated by its facing, and at the end of its
   animation moves it to phase 6. */
void maintain_second_paired_exit_offset(Thing *t) {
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

/* Starts motion 0x36 and clears the actor's owner mark, then returns it to action 1 when the animation ends. */
void play_motion_36_with_initial_held_tick(Thing *t) {
    SlotView *v = (SlotView *)t;

    FIELD(t, s16, 0x54A) = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00679370(t, 0x36, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        D_00386310[v->slot] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].unk0 <= 50.0f)) {
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}

/* Starts motion 0x36 and clears the actor's owner mark, then returns it to action 1 when the animation ends. */
void play_motion_36_with_zero_start_blend(Thing *t) {
    SlotView *v = (SlotView *)t;

    FIELD(t, s16, 0x54A) = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, 0x36, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        D_00386310[v->slot] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].unk0 <= 50.0f)) {
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}

/* Steps the animation at its profile's rate; at the end picks the next action, otherwise reacts when a target is
   found. */
void tick_profile_reaction_then_route(Thing *t) {
    u8 profile = t->unkBA1;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[profile][0]) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (t->unkB1E == 1 && Thing_TakeCandidateTarget(t) != 0) {
        request_spatial_actor_sound_bank12(t, 0xE, 0);
        if (FIELD(t, u8, 0xB1F) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0);
            return;
        }
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 1);
    }
}

/* Steps the animation at its profile's rate; at the end picks the next action, otherwise reacts when a target is
   found. */
void finish_half_turn_reaction(Thing *t) {
    u8 profile = t->unkBA1;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[profile][0]) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (t->unkB1E == 1 && Thing_TakeCandidateTarget(t) != 0) {
        request_spatial_actor_sound_bank12(t, 0xE, 0);
        if (FIELD(t, u8, 0xB1F) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0);
            return;
        }
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 1);
    }
}
