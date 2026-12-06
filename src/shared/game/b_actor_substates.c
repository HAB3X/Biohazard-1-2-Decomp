/* GAME.BIN: choosing and testing the actor state and sub-state bytes. */

#include "common.h"
#include "thing.h"

u16 func_001ADEF0(s32 n);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);

void choose_actor_initial_substate_nineteen_or_one_a_by_random_low_bit_candidate(Thing *t) {
    if (func_001ADEF0(1) & 1) {
        t->unkBA0 = 0x19;
    } else {
        t->unkBA0 = 0x1A;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

s32 test_actor_primary_four_substates_zero_two_ten_eleven_candidate(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 0) {
        return 1;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 0xA) {
        return 1;
    }
    return t->act[1] == 0xB;
}
