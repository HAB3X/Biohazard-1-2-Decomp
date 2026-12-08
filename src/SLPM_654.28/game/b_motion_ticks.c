/* GAME.BIN (File 1 only): the roster actors' turn and motion ticks (half turns, motion 72 to frame twelve) */

#include "common.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s32 error, s32 step);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_00678E60(Thing *t, s32 motion, s8 mode);

/* Steps the animation and turns the actor toward its saved facing, moving on when the turn is done. */
void tick_motion_6d_and_turn_to_saved_yaw(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(FIELD(t, s16, 0x10) - t->rot[1]), 0x800) != 0) {
        t->act[2]++;
    }
}

/* Steps the animation at 1.5 speed and turns the actor toward its saved facing, moving on when the turn is done. */
void tick_motion_73_at_one_and_half_and_turn(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.5f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(FIELD(t, s16, 0x10) - t->rot[1]), 0x800) != 0) {
        t->act[2]++;
    }
}

/* When the entry animation ends, turns the actor half a turn round and starts motion 0x72. */
void tick_half_turn_entry_then_reverse_yaw(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += (s16)0x8000;
        func_00679370(t, 0x72, 0);
    }
}

/* When motion 0x71's animation ends, turns the actor half a turn round and starts motion 0x72. */
void finish_motion_71_reverse_yaw(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += (s16)0x8000;
        func_00679370(t, 0x72, 0);
    }
}

/* When motion 0x71's animation ends, turns the actor half a turn round and starts motion 0x72. */
void finish_motion_71_reverse_yaw_and_select(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += (s16)0x8000;
        func_00679370(t, 0x72, 0);
    }
}

/* Steps motion 0x72 and, at frame 12, moves to the next phase and starts motion 0x6D. */
void tick_motion_72_to_frame_twelve(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->layers[0].unk0 >= 12.0f) {
        t->act[2]++;
        func_00678E60(t, 0x6D, 0);
    }
}

/* Steps motion 0x72 and, at frame 12, moves to the next phase and starts motion 0x73. */
void tick_motion_72(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->layers[0].unk0 >= 12.0f) {
        t->act[2]++;
        func_00678E60(t, 0x73, 0);
    }
}

/* Steps motion 0x72 and, at frame 12, moves to the next phase and starts motion 0x3D. */
void tick_motion_72_until_frame_twelve(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->layers[0].unk0 >= 12.0f) {
        t->act[2]++;
        func_00678E60(t, 0x3D, 0);
    }
}
