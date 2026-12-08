/* GAME.BIN: the first phase bodies of the phase dispatchers (fourth pass) */

#include "common.h"
#include "thing.h"

extern f32 D_0023BF20;

void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00658520(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);

/* Starts motion 7, then picks the actor's next state when the animation ends. */
void func_00656CA0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        FIELD(t, s8, 0xC36) = 0x41;
    case 0:
        t->act[2]++;
        t->parts[33] = 0;
        func_00658760(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            t->parts[33] |= 1;
            if (t->act[0] == 1) {
                select_actor_state_one_pattern_with_health_weighted_rejection(t);
                return;
            }
            func_00658520(t);
        }
        break;
    }
}
