#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_00386310[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void play_motion_38_in_pose_mode_zero_and_return_to_state_one_zero(Thing *t);
void play_motion_3a_plus_variant_in_pose_mode_zero_then_return(Thing *t);
void play_motion_52_clear_owner_binding_and_return_to_state_one_zero(Thing *t);

void play_motion_38_in_pose_mode_zero_and_return_to_state_one_zero(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0xBBB) = 0;
        func_00678E60(t, 0x16, 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        }
        break;
    }
}

void play_motion_3a_plus_variant_in_pose_mode_zero_then_return(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0xBBB) = 0;
        func_00678E60(t, FIELD(t, u8, 0xBC9) + 0x17, 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        }
        break;
    }
}

void play_motion_52_clear_owner_binding_and_return_to_state_one_zero(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0xBBB) = 1;
        func_00678E60(t, 0x2E, 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        }
        break;
    }
}
