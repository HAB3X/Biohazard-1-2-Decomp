/* GAME.BIN: directional reaction start */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void probabilistically_bind_cached_target_and_prime_score_hold_timers_candidate(Thing *t, u8 target);
void route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(Thing *t);

typedef struct {
    u8 pad0[0xA];
    u8 step;
} StepView;

void initialize_directional_reaction_21_or_22_then_route_target_gate_on_completion(Thing *t) {
    StepView *v = (StepView *)t;

    switch (v->step) {
    case 0:
        v->step++;
        probabilistically_bind_cached_target_and_prime_score_hold_timers_candidate(t, FIELD(t, u8, 0xC24));
        if (FIELD(t, u8, 0xB1F) == 0) {
            func_00678E60(t, 0x21, 0);
            break;
        }
        func_00678E60(t, 0x22, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(t);
        }
        break;
    }
}
