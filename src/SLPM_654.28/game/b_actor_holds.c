/* GAME.BIN (File 1 only): motion holds, zero health responses and the paired state ticks of the roster actors */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad54A[0x54A];
    s16 flags;
    u8 padBB1[0x665];
    u8 reachScale;
    u8 delayScale;
    u8 padBD4[0x21];
    f32 dist;
    u8 padC94[0xBC];
    s32 bits;
} HoldView;

extern u8 D_0023BF7C;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

extern u8 D_0071A05E[];
extern u8 D_0071A071[];

typedef struct {
    u8 pad544[0x544];
    s16 hp;
    u8 pad54A[0x4];
    u16 flags;
    u8 padB98[0x64C];
    u8 slot;
    u8 padC94[0xFB];
    s32 bits;
} ZeroHealthView;

extern u8 D_0071A075[];

void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void activate_actor_animation_track_banks(Thing *t);

typedef struct {
    u8 pad54A[0x54A];
    s16 flags;
    u8 padB98[0x64C];
    u8 slot;
    u8 padC94[0xFB];
    s32 bits;
} PairView;

void func_00679370(Thing *t, s32 motion, s8 mode);

/* Plays motion 0x33 and waits for the target to be near, then counts down a wait and moves the actor to action 4. */
void hold_motion_33(Thing *t) {
    HoldView *v = (HoldView *)t;
    f32 reach;
    u8 delay;

    v->flags = 5;
    t->unk32 = 0xFF;
    v->bits |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0x33, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (v->bits & 0x800) {
            reach = 100.0f * (f32)(u32)v->reachScale;
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (v->dist <= reach) {
                t->act[2]++;
                delay = v->delayScale;
                t->unkE = (delay * 0x3C) / D_0023BF7C;
                clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 3);
        }
        break;
    }
}

/* Plays motion 0x32 and waits for the target to be near, then counts down a wait and moves the actor to action 4. */
void hold_motion_32_until_scaled_target(Thing *t) {
    HoldView *v = (HoldView *)t;
    f32 reach;
    u8 delay;

    v->flags = 5;
    t->unk32 = 0xFF;
    v->bits |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0x32, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (v->bits & 0x800) {
            reach = 100.0f * (f32)(u32)v->reachScale;
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (v->dist <= reach) {
                t->act[2]++;
                delay = v->delayScale;
                t->unkE = (delay * 0x3C) / D_0023BF7C;
                clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 1);
        }
        break;
    }
}

/* Plays the two collapse motions (0x12, then 0x14) of an actor whose health is gone. */
void advance_actor_6d_zero_health_two_motion(Thing *t) {
    ZeroHealthView *v = (ZeroHealthView *)t;

    t->unk32 = 0xFF;
    v->bits |= 0x201;
    v->flags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v->hp = 0;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x12, 0.0f);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        D_0071A075[v->slot * 0x60] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x14, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x14, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Plays the two collapse motions (0x13, then 0x15) of an actor whose health is gone. */
void advance_actor_6d_zero_health_descriptors(Thing *t) {
    ZeroHealthView *v = (ZeroHealthView *)t;

    t->unk32 = 0xFF;
    v->bits |= 0x201;
    v->flags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v->hp = 0;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x13, 0.0f);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        D_0071A075[v->slot * 0x60] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x15, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Plays motion 0x33, waits for the actor's record to be active and then for its timer, then moves the actor to
   action 1, substate 0x22. */
void func_00673970(Thing *t) {
    PairView *v = (PairView *)t;
    s16 delay;

    v->flags = 5;
    t->unk32 = 0xFF;
    v->bits |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00679370(t, 0x33, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (D_0071A05E[v->slot * 0x60] != 0) {
            t->act[2]++;
            delay = D_0071A071[v->slot * 0x60];
            t->unkE = (delay * 0x3C) / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x22;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Plays motion 0x32, waits for the actor's record to be active and then for its timer, then moves the actor to
   action 1, substate 0x23. */
void func_00673AC0(Thing *t) {
    PairView *v = (PairView *)t;
    s16 delay;

    v->flags = 5;
    t->unk32 = 0xFF;
    v->bits |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00679370(t, 0x32, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (D_0071A05E[v->slot * 0x60] != 0) {
            t->act[2]++;
            delay = D_0071A071[v->slot * 0x60];
            t->unkE = (delay * 0x3C) / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x23;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
