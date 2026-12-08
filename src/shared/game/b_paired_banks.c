/* GAME.BIN: paired motion bank wait timers and the interaction actor's begin and finish steps. */

#include "common.h"
#include "thing.h"

extern u8 D_0023BF7C;
/* match: declared with 2 entries (8 bytes) so that it is addressed through gp as the original does; its real length is not known. */
extern void (*D_0023B248[2])(Thing *);

/* Runs the handler for the actor's current substate when it has a target. */
void dispatch_actor_6edec0_primary_two_only(Thing *t) {
    if (t->target != NULL) {
        D_0023B248[t->act[1]](t);
    }
}

/* Moves to the next phase, sets a one-second wait scaled by the frame rate and sets the actor's stop bit. */
void begin_actor_6edec0_interaction_wait(Thing *t) {
    t->act[2]++;
    FIELD(t, s16, 0x10) = 0x3C / D_0023BF7C;
    t->parts[33] |= 1;
}
