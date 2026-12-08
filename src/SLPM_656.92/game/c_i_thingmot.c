#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, s32 act, s32 step);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, s32 act, s32 step);
void route_actor_61c3e0_health_or_motion_completion_candidate(Thing *t);

/* Routes the actor by its health and motion: to its dying state, a recovery state or its next action. */
void route_actor_61c3e0_health_or_motion_completion_candidate(Thing *t) {
    if (t->hp <= 0 || t->unkC2E >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 4, 4);
    } else if (t->unk520 == 0x21) {
        transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 1, 0xA);
    } else {
        choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
    }
}
