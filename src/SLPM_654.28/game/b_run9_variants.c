/* GAME.BIN (File 1 only): functions whose original callers use a shorter prototype of a shared callee, run 9 */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_0023BF7C;
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
extern Row60 D_0071A071[];
extern Row60 D_0071A05E[];
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
u16 func_001ADEF0(s32 n);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);

/* Hidden wait: after the row's seconds it shows the actor on motion 0x61 at a random frame (0 to 69); when its
   timer ends it enters state 1/0xC. This one calls the record publisher with two arguments. */
void wait_hidden_for_trigger_then_random_start_motion_61_and_direct_state_one_c(Thing *t) {
    s16 secs;
    u8 set;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 6;
        t->visible = 0;
    case 1:
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            t->visible = 1;
            set = t->set;
            secs = D_0071A071[set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            func_00679280(t, 0x61, 0, (f32)(func_001ADEF0(1) % 70));
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
            t->act[0] = 1;
            t->act[1] = 0xC;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
