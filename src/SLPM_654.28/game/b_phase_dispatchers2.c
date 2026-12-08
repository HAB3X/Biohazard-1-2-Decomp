/* GAME.BIN (File 1 only): the phase dispatchers whose first phase body sat in the same symbol: set the control values, then jump through the actor's phase table */

#include "common.h"
#include "thing.h"

extern void (*D_0023AD80[2])(Thing *t);
extern void (*D_0023AD88[2])(Thing *t);
extern void (*D_0023ADA0[2])(Thing *t);
extern void (*D_0023ADA8[2])(Thing *t);
extern void (*D_0023ADC0[2])(Thing *t);
extern void (*D_0023ADE0[2])(Thing *t);
extern void (*D_0023ADF8[2])(Thing *t);
extern void (*D_0023AE00[2])(Thing *t);
extern void (*D_0023AE28[2])(Thing *t);
extern void (*jtbl_006E5700[])(Thing *t);
extern void (*D_0023AE30[2])(Thing *t);
extern void (*jtbl_006E5720[])(Thing *t);
extern void (*jtbl_006FC4D0[])(Thing *t);
extern void (*D_0023B298[2])(Thing *t);
extern void (*D_0023B2A0[2])(Thing *t);
extern void (*jtbl_00707B38[])(Thing *t);
extern void (*D_0023B394[2])(Thing *t);

/* Sets the actor's control value to 8 and runs the handler for its current phase. */
void dispatch_positive_direction_turn(Thing *t) {
    t->unk54A = 8;
    D_0023AD80[t->act[2]](t);
}

/* Sets the actor's control value to 8 and runs the handler for its current phase. */
void dispatch_negative_direction_turn(Thing *t) {
    t->unk54A = 8;
    D_0023AD88[t->act[2]](t);
}

/* Sets the actor's control value to 8 and runs the handler for its current phase. */
void dispatch_positive_destination_turn(Thing *t) {
    t->unk54A = 8;
    D_0023ADA0[t->act[2]](t);
}

/* Sets the actor's control value to 8 and runs the handler for its current phase. */
void dispatch_negative_destination_turn(Thing *t) {
    t->unk54A = 8;
    D_0023ADA8[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void func_00668BC0(Thing *t) {
    D_0023ADC0[t->act[2]](t);
}

/* Runs the handler for the actor's current wait phase. */
void dispatch_motion_33_wait(Thing *t) {
    D_0023ADE0[t->act[2]](t);
}

/* Runs the handler for the actor's current countdown phase. */
void dispatch_motion_33_countdown(Thing *t) {
    D_0023ADF8[t->act[2]](t);
}

/* Runs the handler for the actor's current reaction phase. */
void dispatch_motion_3d_reaction(Thing *t) {
    D_0023AE00[t->act[2]](t);
}

/* Runs the handler for the actor's current guard phase. */
void dispatch_proxy_guard_bank(Thing *t) {
    D_0023AE28[t->act[2]](t);
}

/* Sets the actor's control value to 15, clears its target and sets two flags, then runs the handler for its
   current phase. */
void dispatch_roster_interaction_bank(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    jtbl_006E5700[t->act[2]](t);
}

/* Sets the actor's control value to 15, clears its target and sets two flags, then runs the handler for its
   current phase. */
void dispatch_two_phase_actor_interaction(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023AE30[t->act[2]](t);
}

/* Sets the actor's control value to 15, clears its target and sets two flags, then runs the handler for its
   current phase. */
void dispatch_actor_eight_phase_interaction(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    jtbl_006E5720[t->act[2]](t);
}

/* Sets two actor flags and runs the handler for its current substate. */
void func_0069AC90(Thing *t) {
    t->unkBA5 = 1;
    t->unk54A |= 0x4;
    jtbl_006FC4D0[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006BEE60(Thing *t) {
    D_0023B298[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006C2B20(Thing *t) {
    D_0023B2A0[t->act[1]](t);
}

/* Sets the actor's control value to 15, clears its target and sets two flags, then runs the handler for its
   current substate. */
void func_006C3480(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    jtbl_00707B38[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006CCA20(Thing *t) {
    D_0023B394[t->act[1]](t);
}
