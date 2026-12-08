/* GAME.BIN (File 1 only): the paired motion bank dispatchers of the roster actors */

#include "common.h"
#include "thing.h"

extern void (*D_006E5440[])(Thing *t, Thing *p);
extern void (*D_006E54A0[])(Thing *t, Thing *p);

void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *p);

/* Runs the handler for the actor's current phase, or hands it on when its partner has left the paired state. */
void dispatch_first_paired_motion_bank(Thing *t) {
    Thing *p = FIELD(t, Thing *, 0x24);
    u8 phase;

    t->unk54A = 0x2C;
    if (FIELD(p, u8, 0x54F) != 0xB0) {
        phase = t->act[2];
        if (phase > 1 && phase < 6) {
            select_actor_action_one_variant_from_session_mode_zero_candidate(t);
            return;
        }
    }
    D_006E5440[t->act[2]](t, p);
}

/* Runs the handler for the actor's current phase, or hands it on when its partner has left the paired state. */
void dispatch_second_paired_motion_bank(Thing *t) {
    Thing *p = FIELD(t, Thing *, 0x24);
    u8 phase;

    t->unk54A = 0x2C;
    if (FIELD(p, u8, 0x54F) != 0xB0) {
        phase = t->act[2];
        if (phase > 1 && phase < 6) {
            select_actor_action_one_variant_from_session_mode_zero_candidate(t);
            return;
        }
    }
    D_006E54A0[t->act[2]](t, p);
}
