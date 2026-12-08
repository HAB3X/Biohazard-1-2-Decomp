/* GAME.BIN (File 1 only): destination turn ticks */

#include "common.h"
#include "ver.h"
#include "thing.h"

f32 func_00341860(f32 x);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

typedef struct {
    u8 pad0[0x38];
    f32 x;
    f32 y;
    f32 z;
    u8 pad44[0xBDA - 0x44];
    s16 turnStep;
    u8 padBDC[0xC44 - 0xBDC];
    f32 goal[3];
    u8 padC50[0xD45 - 0xC50];
    s8 exitDir;
} DestView;

/* Steps the animation and turns the actor toward its destination in the negative direction until it faces it. */
void tick_negative_destination_turn(Thing *t) {
    DestView *v = (DestView *)t;
    f32 dx;
    f32 dz;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(t, v->goal, v->turnStep);
        dx = v->goal[0] - v->x;
        dz = v->goal[2] - v->z;
        if (func_00341860(dx * dx + dz * dz) <= 50.0f || v->exitDir != -1) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* Steps the animation and turns the actor toward its destination in the positive direction until it faces it. */
void tick_positive_destination_turn(Thing *t) {
    DestView *v = (DestView *)t;
    f32 dx;
    f32 dz;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(t, v->goal, v->turnStep);
        dx = v->goal[0] - v->x;
        dz = v->goal[2] - v->z;
        if (func_00341860(dx * dx + dz * dz) <= 50.0f || v->exitDir != 1) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}
