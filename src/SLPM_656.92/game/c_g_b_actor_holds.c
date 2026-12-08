#include "common.h"
#include "ver.h"
#include "thing.h"
typedef struct {
    u8 pad0[0x546];
    s16 flags;
    u8 pad548[0xBC9 - 0x548];
    u8 reachScale;
    u8 delayScale;
    u8 padBCB[0xBEC - 0xBCB];
    f32 dist;
    u8 padBF0[0xCB0 - 0xBF0];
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
    u8 pad0[0x546];
    s16 flags;
    u8 pad548[0xBB0 - 0x548];
    u8 slot;
    u8 padBB1[0xCB0 - 0xBB1];
    s32 bits;
} PairView;
void func_00679370(Thing *t, s32 motion, s8 mode);

void f2_func_00678E60(Thing *t);
void func_00678FE0(Thing *t);
void func_00682350(Thing *t);
void func_006824A0(Thing *t);

/* Plays motion 0x13 and waits for the target to be near, then counts down a wait and moves the actor to action 4. */
void f2_func_00678E60(Thing *t) {
    HoldView *v = (HoldView *)t;
    f32 reach;
    u8 delay;

    v->flags = 5;
    t->unk32 = 0xFF;
    v->bits |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0x13, 0);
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

/* Plays motion 0x12 and waits for the target to be near, then counts down a wait and moves the actor to action 4. */
void func_00678FE0(Thing *t) {
    HoldView *v = (HoldView *)t;
    f32 reach;
    u8 delay;

    v->flags = 5;
    t->unk32 = 0xFF;
    v->bits |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0x12, 0);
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

void func_00682350(Thing *t) {
    PairView *v = (PairView *)t;
    s16 delay;

    v->flags = 5;
    t->unk32 = 0xFF;
    v->bits |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00679370(t, 0x13, 0);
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

void func_006824A0(Thing *t) {
    PairView *v = (PairView *)t;
    s16 delay;

    v->flags = 5;
    t->unk32 = 0xFF;
    v->bits |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00679370(t, 0x12, 0);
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
