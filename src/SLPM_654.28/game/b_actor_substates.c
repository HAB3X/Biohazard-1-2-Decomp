/* GAME.BIN (File 1 only): choosing and testing the actor state and sub-state bytes. */

#include "common.h"
#include "thing.h"

void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);

/* Puts the actor in action 1 with substate 1 or 0xA, by a flag, and publishes the choice. */
void choose_actor_initial_substate(Thing *t) {
    if (FIELD(t, s16, 0xD60) != 0) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 0xA;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Picks the actor's substate (7, 8 or 4) from its mode byte. */
void select_actor_substate(Thing *t) {
    s8 mode = t->unkD45;

    if (mode == 1) {
        t->act[1] = 7;
    } else if (mode == -1) {
        t->act[1] = 8;
    } else {
        t->act[1] = 4;
    }
}
