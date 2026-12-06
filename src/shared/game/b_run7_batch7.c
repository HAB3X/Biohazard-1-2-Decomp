/* GAME.BIN (both games) */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

void activate_actor_animation_track_banks(Thing *t);
void func_0068DF20(Thing *t, s32 motion, s32 set, s32 c, f32 d);
void func_0068DF90(Thing *t, s32 mode);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, u8 kind);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void save_actor_6c_state_and_dispatch_variant_default_action_candidate(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
typedef struct {
    f32 speed;
    u8 pad[8];
} Speed12;
extern Speed12 D_006F4DC0[];

void func_0068D900(Thing *t) {
    u8 step;
    u8 row;

    step = t->act[2];
    switch (step) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        func_0068DF20(t, 0xD, 0xA, 0, 0.0f);
        if (t->act[2] == 0xFF) {
            FIELD(t, s8, VER(0xC36, 0xC54)) = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        row = FIELD(t, u8, VER(0xBA1, 0xBB9));
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[row].speed);
        if (FIELD(t, s8, 0x1F1) & 0x40) {
            if (FIELD(t, s16, VER(0xC2E, 0xC4C)) >= 0x3E8) {
                t->act[2]++;
                func_0068DF20(t, 2, 0xA, 0, 0.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            } else {
                func_0068DF90(t, 0);
            }
        }
        break;
    case 2:
        row = FIELD(t, u8, VER(0xBA1, 0xBB9));
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[row].speed);
        if (FIELD(t, s8, 0x1F1) & 0x40) {
            func_0068DF90(t, 0);
        }
        break;
    }
}

void wait_actor_6c_policy_then_play_motion_two_for_scaled_record_timer_candidate(Thing *t) {
    u8 step;
    s16 n;

    FIELD(t, s16, VER(0x54A, 0x546)) = 5;
    t->unk32 = 0xFF;
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x209;
    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        t->visible = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 48.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n <= 0) {
            t->unkE = 0;
            if (Thing_PickTarget(t, 0xFA) != 0) {
                t->act[2]++;
                t->unkE = FIELD(t, u8, VER(0xBB1, 0xBC9)) * 0xA;
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        n = t->unkE - 1;
        t->unkE = n;
        if (n <= 0) {
            save_actor_6c_state_and_dispatch_variant_default_action_candidate(t);
        }
        break;
    }
}

s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void choose_actor_6c_path_action_by_selected_route_value_and_alignment_candidate(Thing *t);

void wait_actor_6c_motion_zero_cycles_then_delay_route_action_candidate(Thing *t) {
    u8 step;
    s16 n;

    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                save_actor_6c_state_and_dispatch_variant_default_action_candidate(t);
            }
        } else {
            if (Thing_PickTarget(t, 0xFA) != 0) {
                t->act[2]++;
                FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, VER(0xC86, 0xCA2)));
            }
        }
        break;
    case 2:
        n = FIELD(t, s16, 0xC) - 1;
        FIELD(t, s16, 0xC) = n;
        if (n < 0) {
            if (Thing_PickTarget(t, 0xFA) != 0) {
                choose_actor_6c_path_action_by_selected_route_value_and_alignment_candidate(t);
            } else {
                t->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

