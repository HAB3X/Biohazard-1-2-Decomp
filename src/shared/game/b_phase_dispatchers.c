/* GAME.BIN: the per-phase tail dispatchers: each sets a control value, then jumps through its table to the function of the actor's current phase */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern void (*jtbl_006E0520[])(Thing *t);
extern void (*jtbl_006E5200[])(Thing *t);
extern void (*jtbl_006E5310[])(Thing *t);
extern void (*jtbl_006E5340[])(Thing *t);
extern void (*jtbl_006E5360[])(Thing *t);
extern void (*jtbl_006E53E8[])(Thing *t);
extern void (*jtbl_006E53F8[])(Thing *t);
extern void (*jtbl_006E5518[])(Thing *t);
extern void (*jtbl_006E5530[])(Thing *t);
extern void (*jtbl_006E55C8[])(Thing *t);
extern void (*jtbl_006E4C40[])(Thing *t);
extern void (*jtbl_006FB890[])(Thing *t);
extern void (*jtbl_006FB8B0[])(Thing *t);
extern void (*jtbl_006FD110[])(Thing *t);
extern void (*jtbl_006FFFB8[])(Thing *t);

/* Runs the handler for the actor's current substate. */
void func_00656C80(Thing *t) {
    jtbl_006E0520[t->act[1]](t);
}

/* Runs the handler for the actor's current phase. */
void func_00665A20(Thing *t) {
    jtbl_006E5200[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void func_00666F90(Thing *t) {
    jtbl_006E5310[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_target_heading_detour(Thing *t) {
    jtbl_006E5340[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_probe_interaction_alignment(Thing *t) {
    jtbl_006E5360[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_motion_33_cycle_wait(Thing *t) {
    jtbl_006E53E8[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_slow_turn_route_walk(Thing *t) {
    jtbl_006E53F8[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_motion_3c_turn_sequence(Thing *t) {
    jtbl_006E5518[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_target_half_turn_reaction(Thing *t) {
    jtbl_006E5530[t->act[2]](t);
}

/* Sets the actor's control value to 44, sets its mode flag, clears its target and runs the handler for its current
   phase. */
void dispatch_falling_motion_24(Thing *t) {
    t->unk54A = 44;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    jtbl_006E55C8[t->act[2]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00673C10(Thing *t) {
    jtbl_006E4C40[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_0068C840(Thing *t) {
    jtbl_006FB890[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void dispatch_primary_two_and_tick_motion_c(Thing *t) {
    jtbl_006FB8B0[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void dispatch_actor_6d_primary_two(Thing *t) {
    jtbl_006FD110[t->act[1]](t);
}

/* Runs the handler for the actor's current phase. */
void func_006BB400(Thing *t) {
    jtbl_006FFFB8[t->act[2]](t);
}
