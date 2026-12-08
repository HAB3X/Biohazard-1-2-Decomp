/* GAME.BIN (File 1 only): the per-phase tail dispatchers: each sets a control value, then jumps through its table to the function of the actor's current phase */

#include "common.h"
#include "thing.h"

extern void (*jtbl_006E5210[])(Thing *t);
extern void (*jtbl_006E5220[])(Thing *t);
extern void (*jtbl_006E5270[])(Thing *t);
extern void (*jtbl_006E5300[])(Thing *t);
extern void (*jtbl_006E53C0[])(Thing *t);
extern void (*jtbl_006E53D0[])(Thing *t);
extern void (*jtbl_006E5558[])(Thing *t);
extern void (*jtbl_006E55B0[])(Thing *t);
extern void (*jtbl_006E55E0[])(Thing *t);
extern void (*jtbl_006E4B20[])(Thing *t);
extern void (*jtbl_006E56D0[])(Thing *t);
extern void (*jtbl_006E4C60[])(Thing *t);
extern void (*jtbl_006FC4C0[])(Thing *t);
extern void (*jtbl_006FE3B0[])(Thing *t);
extern void (*jtbl_006FE3C0[])(Thing *t);
extern void (*jtbl_00707AE0[])(Thing *t);

/* Sets the actor's control value to 8 and runs the handler for its current phase. */
void dispatch_motion_b_wait_phases(Thing *t) {
    t->unk54A = 8;
    jtbl_006E5210[t->act[2]](t);
}

/* Sets the actor's control value to 8 and runs the handler for its current phase. */
void dispatch_motion_d_wait_phases(Thing *t) {
    t->unk54A = 8;
    jtbl_006E5220[t->act[2]](t);
}

/* Runs the handler for the actor's current chase phase. */
void dispatch_chase_phases(Thing *t) {
    jtbl_006E5270[t->act[2]](t);
}

/* Runs the handler for the actor's current patrol phase. */
void dispatch_patrol_entry_loop_and_recheck(Thing *t) {
    jtbl_006E5300[t->act[2]](t);
}

/* Runs the handler for the actor's current chase phase. */
void dispatch_home_limited_chase(Thing *t) {
    jtbl_006E53C0[t->act[2]](t);
}

/* Sets the actor's control value to 5, clears its target and runs the handler for its current phase. */
void func_00668E30(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    jtbl_006E53D0[t->act[2]](t);
}

/* Sets the actor's control value to 13, sets a flag and runs the handler for its current phase. */
void func_0066C600(Thing *t) {
    t->unk54A = 13;
    t->unkC82 = 1;
    jtbl_006E5558[t->act[2]](t);
}

/* Runs the handler for the actor's current half-turn phase. */
void dispatch_motion_6d_half_turn_exit(Thing *t) {
    jtbl_006E55B0[t->act[2]](t);
}

/* Runs the handler for the actor's current half-turn phase. */
void dispatch_motion_73_half_turn_exit(Thing *t) {
    jtbl_006E55E0[t->act[2]](t);
}

/* Runs the handler for the actor's current substate. */
void func_0066E140(Thing *t) {
    jtbl_006E4B20[t->act[1]](t);
}

/* Sets the actor's control value to 8 and runs the handler for its current phase. */
void dispatch_directional_interaction_bank(Thing *t) {
    t->unk54A = 8;
    jtbl_006E56D0[t->act[2]](t);
}

/* Runs the handler for the actor's current substate. */
void dispatch_actor_primary_seven_response(Thing *t) {
    jtbl_006E4C60[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_0069A620(Thing *t) {
    jtbl_006FC4C0[t->act[1]](t);
}

/* Clears the actor's target and runs the handler for its current variant. */
void dispatch_actor_6d75d0_response(Thing *t) {
    t->unk32 = 0xFF;
    jtbl_006FE3B0[t->unk4](t);
}

/* Clears the actor's target and runs the handler for its current variant. */
void dispatch_actor_6d75d0_recovery(Thing *t) {
    t->unk32 = 0xFF;
    jtbl_006FE3C0[t->unk4](t);
}

/* Runs the handler for the actor's current substate. */
void func_006BF7B0(Thing *t) {
    jtbl_00707AE0[t->act[1]](t);
}
