/* GAME.BIN (File 1 only): the roster actors' turn and motion ticks (half turns, motion 72 to frame twelve) */

#include "common.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s32 error, s32 step);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_00678E60(Thing *t, s32 motion, s8 mode);

void tick_motion_6d_and_turn_to_saved_yaw_then_advance(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(FIELD(t, s16, 0x10) - FIELD(t, s16, 0x92)), 0x800) != 0) {
        t->act[2]++;
    }
}

void tick_motion_73_at_one_and_half_and_turn_to_saved_yaw_then_advance(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.5f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(FIELD(t, s16, 0x10) - FIELD(t, s16, 0x92)), 0x800) != 0) {
        t->act[2]++;
    }
}

void tick_half_turn_entry_then_reverse_yaw_and_select_motion_72(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        FIELD(t, s16, 0x92) += (s16)0x8000;
        func_00679370(t, 0x72, 0);
    }
}

void finish_motion_71_reverse_yaw_and_select_motion_72_for_6d_exit(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        FIELD(t, s16, 0x92) += (s16)0x8000;
        func_00679370(t, 0x72, 0);
    }
}

void finish_motion_71_reverse_yaw_and_select_motion_72_for_73_exit(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        FIELD(t, s16, 0x92) += (s16)0x8000;
        func_00679370(t, 0x72, 0);
    }
}

void tick_motion_72_to_frame_twelve_then_select_motion_6d(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (FIELD(t, f32, 0x1E4) >= 12.0f) {
        t->act[2]++;
        func_00678E60(t, 0x6D, 0);
    }
}

void tick_motion_72_to_frame_twelve_then_select_motion_73(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (FIELD(t, f32, 0x1E4) >= 12.0f) {
        t->act[2]++;
        func_00678E60(t, 0x73, 0);
    }
}

void tick_motion_72_until_frame_twelve_then_select_motion_3d(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (FIELD(t, f32, 0x1E4) >= 12.0f) {
        t->act[2]++;
        func_00678E60(t, 0x3D, 0);
    }
}
