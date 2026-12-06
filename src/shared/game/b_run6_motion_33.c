/* GAME.BIN: motion 33 handoff phase */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0x54A];
    s16 flags;
    u8 pad54C[0x64C];
    u8 slot;
    u8 padB99[0xA];
    u8 mode;
    u8 padBA4[0x1];
    u8 hold;
} StartView;

extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0023BF7C;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

void select_motion_33_then_directly_handoff_to_state_one_1e_with_retained_wait_paths(Thing *t) {
    StartView *v = (StartView *)t;
    s16 delay;

    v->flags = 5;
    v->hold = 1;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x201;
    FIELD(t, s32, 0xC94) |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v->mode = 1;
        func_00678E60(t, 0x33, 0);
        t->act[0] = 1;
        t->act[1] = 0x1E;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    case 1:
        if (D_0071A05E[v->slot * 0x60] != 0) {
            t->act[2]++;
            delay = D_0071A071[v->slot * 0x60];
            t->unkE = (delay * 0x3C) / D_0023BF7C;
            FIELD(t, s8, 0xC2B) = 0xC;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 5);
        }
        break;
    }
}
