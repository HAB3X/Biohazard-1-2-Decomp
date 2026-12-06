/* GAME.BIN: motion holds, zero health responses and the paired state ticks of the roster actors */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_0023BF7C;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

typedef struct {
    u8 pad54A[VER(0x54A, 0x546)];
    s16 flags;
    u8 padB98[VER(0x64C, 0x668)];
    u8 slot;
    u8 padBA3[0xA];
    u8 mode;
    u8 padBA5[0x1];
    u8 hold;
    u8 padC2B[VER(0x85, 0x8A)];
    s8 code;
    u8 padC94[VER(0x68, 0x67)];
    s32 bits;
} RosterHoldView;

extern u8 D_0071A05E[];
extern u8 D_0071A071[];

void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);

void hold_motion_32_until_roster_trigger_then_delay_state_four_one(Thing *t) {
    RosterHoldView *v = (RosterHoldView *)t;
    s16 delay;

    v->flags = 5;
    t->unk32 = 0xFF;
    v->bits |= 0x201;
    v->hold = 1;
    v->bits |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v->mode = 2;
        func_00678E60(t, VER(0x32, 0x12), 0);
        break;
    case 1:
        if (D_0071A05E[v->slot * 0x60] != 0) {
            t->act[2]++;
            delay = D_0071A071[v->slot * 0x60];
            t->unkE = (delay * 0x3C) / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 1);
        }
        break;
    }
}

void hold_motion_33_until_roster_trigger_then_delay_state_four_c(Thing *t) {
    RosterHoldView *v = (RosterHoldView *)t;
    s16 delay;

    v->flags = 5;
    v->hold = 1;
    t->unk32 = 0xFF;
    v->bits |= 0x201;
    v->bits |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v->mode = 1;
        func_00678E60(t, VER(0x33, 0x13), 0);
        break;
    case 1:
        if (D_0071A05E[v->slot * 0x60] != 0) {
            t->act[2]++;
            delay = D_0071A071[v->slot * 0x60];
            t->unkE = (delay * 0x3C) / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
        }
        break;
    }
}

void hold_motion_32_then_publish_pending_code_c_until_state_one_nine(Thing *t) {
    RosterHoldView *v = (RosterHoldView *)t;
    s16 delay;

    v->flags = 5;
    v->hold = 1;
    t->unk32 = 0xFF;
    v->bits |= 0x201;
    v->bits |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v->mode = 1;
        func_00678E60(t, VER(0x32, 0x12), 0);
        break;
    case 1:
        if (D_0071A05E[v->slot * 0x60] != 0) {
            t->act[2]++;
            delay = D_0071A071[v->slot * 0x60];
            t->unkE = (delay * 0x3C) / D_0023BF7C;
            v->code = 0xC;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 9);
        }
        break;
    }
}
