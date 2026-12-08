#include "common.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s32 error, s32 step);
void func_0067BE80(Thing *t);
void func_0067C340(Thing *t);

/* Steps the animation and turns the actor toward its saved facing, moving on when the turn is done. */
void func_0067BE80(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(FIELD(t, s16, 0x10) - t->rot[1]), 0x800) != 0) {
        t->act[2]++;
    }
}

/* Steps the animation at 1.5 speed and turns the actor toward its saved facing, moving on when the turn is done. */
void func_0067C340(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.5f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(FIELD(t, s16, 0x10) - t->rot[1]), 0x800) != 0) {
        t->act[2]++;
    }
}
