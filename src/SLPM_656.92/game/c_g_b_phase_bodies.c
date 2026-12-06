#include "common.h"
#include "thing.h"
void func_00678E60(Thing *t, s32 motion, s8 mode);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);

void func_006AEC20(Thing *t);
void func_0067BD00(Thing *t);

void func_006AEC20(Thing *t) {
    FIELD(t, s32, 0xCB0) |= 0x201;
    FIELD(t, u16, 0x546) |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (FIELD(t, s16, 0x540) > 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 1);
            } else {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 2);
            }
        }
        break;
    }
}

void func_0067BD00(Thing *t) {
    s16 yaw;

    FIELD(t, s16, 0x10) = FIELD(t, s16, 0xBF4) + t->rot[1];
    yaw = FIELD(t, s16, 0xBF4);
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        func_00678E60(t, 0x40, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x1A, 0);
    }
    FIELD(t, u8, 0x115) &= 0xFE;
    FIELD(t, s32, 0xCB0) &= ~0x20;
}
