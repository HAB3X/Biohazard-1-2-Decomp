/* GAME.BIN (File 1 only) */

#include "common.h"
#include "ver.h"
#include "thing.h"

void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

extern void (*D_006E5580[])(Thing *t);
extern void (*D_006E54F0[])(Thing *t);

/* Runs the handler for the actor's current phase, or saves its state and enters a new one when its partner has
   left the paired state. */
void dispatch_roster_paired_bank(Thing *t) {
    Thing *p;
    u8 step;

    p = t->target;
    FIELD(t, s16, 0x54A) = 0x2C;
    FIELD(t, s8, 0xC82) = 1;
    if (FIELD(p, u8, 0x54F) != 0xB0) {
        step = t->act[2];
        if (step > 1 && step <= 4) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 7);
            return;
        }
    }
    D_006E5580[t->act[2]](t);
}
/* Runs the handler for the actor's current phase, or saves its state and enters a new one when its partner has
   left the paired state. */
void dispatch_third_paired_bank(Thing *t) {
    Thing *p;
    u8 step;

    p = t->target;
    FIELD(t, s16, 0x54A) = 0x2C;
    if (FIELD(p, u8, 0x54F) != 0xB0) {
        step = t->act[2];
        if (step > 1 && step <= 4) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x1C);
            return;
        }
    }
    D_006E54F0[t->act[2]](t);
}

