#include "common.h"
#include "ver.h"
#include "thing.h"

void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);

void choose_actor_6c_primary_one_secondary_e_and_reset_timers_candidate(Thing *t) {
    t->unkBA0 = 0xE;
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
    FIELD(t, u8, 0xC54) = 1;
}
