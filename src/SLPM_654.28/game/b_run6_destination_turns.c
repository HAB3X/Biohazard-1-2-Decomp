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

s16 func_00346C50(const f32 *from, const f32 *to);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

typedef struct {
    f32 v[3];
} V3;

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0x38 - 0xB];
    V3 pos;
    u8 pad44[0xC37 - 0x44];
    u8 flag;
    u8 padC38[0xC44 - 0xC38];
    V3 route;
    u8 padC50[0xC9A - 0xC50];
    u8 prevNode;
    u8 node;
    u8 padC9C[0xD6C - 0xC9C];
    V3 dest;
} RouteView;

/* Starts walking to the destination: the route point is the destination itself when the straight line is clear, else the next navigation point. */
void func_00667F80(Thing *t);
#ifdef NON_MATCHING   /* 91 vs 91 instructions, 43 differ: the compiler schedules the copies of the position and destination and the 20.0f constant load in another order, and the probe offset is stored z, y, x in the original */
void func_00667F80(Thing *t) {
    RouteView *v = (RouteView *)t;
    s32 blocked;
    V3 hit;
    V3 normal;
    V3 off;
    V3 from;
    V3 to;

    v->step++;
    from = v->pos;
    to = v->dest;
    from.v[1] += 20.0f;
    to.v[1] += 20.0f;
    off.v[0] = 0.0f;
    off.v[1] = 20.0f;
    off.v[2] = func_00341860((to.v[0] - from.v[0]) * (to.v[0] - from.v[0]) + (to.v[2] - from.v[2]) * (to.v[2] - from.v[2]));
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off.v, func_00346C50(from.v, to.v), hit.v, normal.v) == 1 || Coll_IsBlockedOnGrid0(from.v, to.v, 0x20FFFF, 0, &blocked) != 1) {
        v->route = v->dest;
    } else {
        v->prevNode = v->node;
        v->node = Nav_NextPoint(v->route.v, v->dest.v, v->pos.v);
    }
    func_00678E60(t, 8, 0);
    activate_actor_animation_track_banks(t);
    v->flag = 1;
}
#endif
