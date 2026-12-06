/* GAME.BIN: actor phase functions of the roster actors (6c, 6d, 6edec0) and the fixed scene sound tasks */

#include "common.h"
#include "thing.h"
#include "ver.h"

u16 func_001ADEF0(s32 n);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_actor_6c_state_and_dispatch_variant_default_action_candidate(Thing *t);
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void choose_actor_6c_path_action_by_selected_route_value_and_alignment_candidate(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);

extern f32 D_006F4DC0[][3];

void steer_actor_6c_from_vertical_bounds_or_normal_flagged_surface_candidate(Thing *t);

extern f32 D_006F4DC8[][3];
extern u8 D_0023BF7C;

void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);

typedef struct {
    u8 pad[0x10];
    s16 timer;
} TimerView;

void request_spatial_actor_sound_in_bank_twelve_candidate(Thing *t, s32 sound, s32 a);
void func_006BBB60(Thing *t, s32 a, s32 b);
void func_006BBF30(Thing *t, s32 motion);

void play_actor_6c_motion_two_to_frame_48_then_default_four_candidate(Thing *t) {
    FIELD(t, u8, VER(0xBA5, 0xBBD)) = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 48.0f)) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
        }
        break;
    }
}

void play_actor_6c_motion_zero_then_admit_route_action_on_expiry_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0 && Thing_PickTarget(t, 0xFA) != 0) {
            choose_actor_6c_path_action_by_selected_route_value_and_alignment_candidate(t);
        }
        break;
    }
}

void play_actor_6c_motion_e_with_floor_clamp_then_default_four_candidate(Thing *t) {
    FIELD(t, u8, VER(0xBA5, 0xBBD)) = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xE, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
        }
        if (!(FIELD(t, f32, VER(0xD28, 0xD40)) <= t->pos[1])) {
            t->pos[1] = FIELD(t, f32, VER(0xD28, 0xD40));
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
        }
        break;
    }
}

void play_actor_6c_motions_12_13_then_primary_three_six_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x12, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 3, 6);
        }
        break;
    }
}

void rotate_actor_6c_yaw_by_signed_100_until_action_timer_expires_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, s16, 0xC) != 0) {
            FIELD(t, s16, 0x9A) = 0x100;
        } else {
            FIELD(t, s16, 0x9A) = -0x100;
        }
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->rot[1] += FIELD(t, s16, 0x9A);
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_actor_6c_state_and_dispatch_variant_default_action_candidate(t);
        }
        break;
    }
}

void play_actor_6c_mode_three_motion_then_half_turn_and_default_four_candidate(Thing *t) {
    FIELD(t, u16, VER(0x54A, 0x546)) |= 1;
    FIELD(t, u8, VER(0xBA5, 0xBBD)) = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, VER(0xBA3, 0xBBB)) = 3;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 3, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 48.0f);
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
        }
        break;
    }
}

void walk_actor_6c_until_timer_route_policy_or_surface_steering_candidate(Thing *t) {
    u8 profile;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE <= 0) {
            save_actor_6c_state_and_dispatch_variant_default_action_candidate(t);
        } else if (Thing_PickTarget(t, 0xFA) != 0) {
            choose_actor_6c_path_action_by_selected_route_value_and_alignment_candidate(t);
        } else {
            steer_actor_6c_from_vertical_bounds_or_normal_flagged_surface_candidate(t);
        }
        profile = FIELD(t, u8, VER(0xBA1, 0xBB9));
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]);
        break;
    }
}

void advance_actor_6d_descriptor_fourteen_followup_response_candidate(Thing *t) {
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x201;
    FIELD(t, u16, VER(0x54A, 0x546)) |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 4);
            } else {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 5);
            }
        }
        break;
    }
}

void advance_actor_6d_descriptor_twelve_response_candidate(Thing *t) {
    u8 profile;

    if (t->target != NULL) {
        FIELD(t, u16, VER(0x54A, 0x546)) |= 8;
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xC, 0.0f);
            FIELD(t, u8, 0x115) &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x80, 1);
            break;
        case 1:
            profile = FIELD(t, u8, VER(0xBA1, 0xBB9));
            if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[profile][0]) > 0) {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
                t->unk12 = 0x12C / D_0023BF7C;
            }
            break;
        }
    }
}

void tick_actor_6edec0_idle_timer_sound_and_near_link_admission_candidate(Thing *t) {
    TimerView *v = (TimerView *)t;

    if (--v->timer <= 0) {
        v->timer = VER(0x1E, 0x96);
        request_spatial_actor_sound_in_bank_twelve_candidate(t, func_001ADEF0(1) % 2 + 0x32, 0);
    }
    if (Thing_PickTarget(t, 0xFA) != 0 && t->target != NULL && FIELD(t, f32, VER(0xBD4, 0xBEC)) <= 500.0f) {
        func_006BBB60(t, 2, 0);
    }
}

void tick_actor_6edec0_interaction_entry_animation_or_forced_exit_candidate(Thing *t) {
    if (FIELD(t, u8, VER(0xB1E, 0xB36)) == 6) {
        t->act[2] = 5;
        if (FIELD(t, u8, VER(0xC39, 0xC57)) != 0) {
            func_006BBF30(t, 5);
        } else {
            func_006BBF30(t, 8);
        }
        t->unk32 = 0xFF;
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 3;
        if (FIELD(t, u8, VER(0xC39, 0xC57)) != 0) {
            func_006BBF30(t, 4);
        } else {
            func_006BBF30(t, 7);
        }
        activate_actor_animation_track_banks(t);
    }
}
