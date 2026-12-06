/* GAME.BIN: initial motion, recovery 29 and directional reaction */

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
s8 func_00679430(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);

void choose_initial_motion_then_wait_roster_trigger_and_duration_before_authority_reset(Thing *t) {
    StartView *v = (StartView *)t;
    s16 delay;

    v->flags = 5;
    v->hold = 1;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v->mode = 0;
        func_00678E60(t, func_00679430(t), 0);
        activate_actor_animation_track_banks(t);
        FIELD(t, s8, 0xC37) = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (D_0071A05E[v->slot * 0x60] != 0) {
            t->act[2]++;
            delay = D_0071A071[v->slot * 0x60];
            t->unkE = (delay * 0x3C) / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
        break;
    }
}
