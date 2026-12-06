#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);

void turn_to_interaction_yaw_then_snap_full_goal_pose_and_advance_phase(Thing *t) {
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s32, 0xAC8) - FIELD(t, s16, 0x92), 0x800) != 0) {
        FIELD(t, u8, 0xA)++;
        FIELD(t, Vec3, 0x38) = FIELD(t, Vec3, 0xD60);
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}
