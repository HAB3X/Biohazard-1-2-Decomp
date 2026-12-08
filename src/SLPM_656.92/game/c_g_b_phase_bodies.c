#include "common.h"
#include "thing.h"
void func_00678E60(Thing *t, s32 motion, s8 mode);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);

void func_006AEC20(Thing *t);
void func_0067BD00(Thing *t);

/* Starts motion 0xF, then moves the actor to action 4 by its health when the animation ends. */
void func_006AEC20(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 1);
            } else {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 2);
            }
        }
        break;
    }
}

/* Starts one of two turning motions by whether the target lies behind the actor. */
void func_0067BD00(Thing *t) {
    s16 yaw;

    FIELD(t, s16, 0x10) = t->unkBD8 + t->rot[1];
    yaw = t->unkBD8;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        func_00678E60(t, 0x40, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x1A, 0);
    }
    t->parts[33] &= 0xFE;
    t->unkC94 &= ~0x20;
}
