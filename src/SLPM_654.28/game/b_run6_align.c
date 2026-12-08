/* GAME.BIN (File 1 only): heading alignment and primary four response */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern f32 D_00239E70;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void func_00678E60(Thing *t, s32 motion, s8 mode);

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0xC37 - 0xB];
    u8 played;
} AlignView;

/* Turns the actor toward its stored heading while its animation plays, then starts the next motion. */
void align_to_stored_heading(Thing *t) {
    AlignView *v = (AlignView *)t;
    s16 step;

    FIELD(t, s8, 0xC82) = 1;
    if (v->played != 0) {
        tick_actor_animation_tracks_candidate(t, D_00239E70);
        step = t->unkBDA * 3;
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
        step = t->unkBDA;
    }
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s16, 0x10) - t->rot[1], step) != 0) {
        v->step++;
        if (t->unkD45 == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 7);
        } else if (t->unkD45 == -1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 8);
        } else if (v->played == 0) {
            func_00678E60(t, 8, 0);
        }
        v->played = 1;
    }
}
