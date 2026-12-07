#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 a, s32 b);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);

void func_005DE500(Thing *t) {
    s16 hp = FIELD(t, s16, 0x540);

    if (hp <= 0 || FIELD(t, s16, 0xC4C) >= 1000) {
        if (hp < 0) {
            (*(s16 *)((s32)t + 0x540)) = 0;
        }
        if (t->act[1] == 2) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 3, 3);
        } else {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 4, 3);
        }
    } else {
        if (FIELD(t, f32, 0xBEC) > 300.0f) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, 4);
        } else {
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
        }
    }
}
