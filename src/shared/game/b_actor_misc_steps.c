/* GAME.BIN: small actor steps: enter a state and publish, the task digit compare, the player status bit script op and the per-state dispatch. */

#include "common.h"
#include "object.h"
#include "thing.h"

extern void (*D_00709230[])(Thing *);

void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 a);

/* Sends the actor's one-time event for the scenario and runs the handler for its current substate. */
void func_006D0360(Thing *t) {
    send_once_actor_event_from_four_scenario_tables_candidate(t, 0);
    D_00709230[t->act[1]](t);
}
