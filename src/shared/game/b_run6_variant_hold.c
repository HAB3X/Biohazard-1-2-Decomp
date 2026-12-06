/* GAME.BIN: variant hold */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad54A[0x54A];
    s16 flags;
    u8 padB98[0x64C];
    u8 slot;
    u8 padBA3[0xA];
    u8 mode;
    u8 padBA4[0x1];
    u8 hold;
    u8 padBB1[0xB];
    u8 variant;
    u8 padBB2[0xE2];
    s32 bits;
} VariantHoldView;

extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0023BF7C;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

void hold_variant_motion_3a_or_3b_until_roster_trigger_then_state_four_six(Thing *t) {
    VariantHoldView *v = (VariantHoldView *)t;
    s16 delay;

    v->flags = 5;
    v->hold = 1;
    t->unk32 = 0xFF;
    v->bits |= 0x201;
    v->bits |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (v->variant == 0) {
            v->mode = 3;
            func_00678E60(t, 0x3A, 0);
        } else {
            v->mode = 4;
            func_00678E60(t, 0x3B, 0);
        }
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
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 6);
        }
        break;
    }
}
