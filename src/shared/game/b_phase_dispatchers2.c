/* GAME.BIN: the phase dispatchers whose first phase body sat in the same symbol: set the control values, then jump through the actor's phase table */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern void (*D_0023AD70[2])(Thing *t);
extern void (*D_0023AD78[2])(Thing *t);
extern void (*D_0023AD90[2])(Thing *t);
extern void (*jtbl_006E5320[])(Thing *t);
extern void (*D_0023AD98[2])(Thing *t);
extern void (*D_0023ADB0[2])(Thing *t);
extern void (*D_0023ADB8[2])(Thing *t);
extern void (*D_0023ADC8[2])(Thing *t);
extern void (*D_0023ADD0[2])(Thing *t);
extern void (*D_0023ADD8[2])(Thing *t);
extern void (*jtbl_006E5410[])(Thing *t);
extern void (*D_0023ADE8[2])(Thing *t);
extern void (*D_0023ADF0[2])(Thing *t);
extern void (*D_0023AE08[2])(Thing *t);
extern void (*D_0023AE10[2])(Thing *t);
extern void (*D_0023AE20[2])(Thing *t);
extern void (*D_0023B020[2])(Thing *t);
extern void (*D_0023B050[2])(Thing *t);
extern void (*D_0023B068[2])(Thing *t);
extern void (*D_0023B270[2])(Thing *t);
extern void (*D_0023B278[2])(Thing *t);
extern void (*D_0023B254[2])(Thing *t);
extern void (*D_0023B258[2])(Thing *t);
extern void (*D_0023B390[2])(Thing *t);
extern void (*D_0023B398[2])(Thing *t);

/* Runs the handler for the actor's current phase. */
void dispatch_three_cycle_motion_five(Thing *t) {
    D_0023AD70[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_short_idle_hold(Thing *t) {
    D_0023AD78[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_target_facing_motion_46(Thing *t) {
    D_0023AD90[t->act[2]](t);
}

/* Sets the actor's control value to 5 and its flags, clears its target and runs the handler for its current phase. */
void dispatch_motion_61_timed_action(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    jtbl_006E5320[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_program_destination(Thing *t) {
    D_0023AD98[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_destination_approach(Thing *t) {
    D_0023ADB0[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_return_to_variant_home(Thing *t) {
    D_0023ADB8[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_continuous_route_walk(Thing *t) {
    D_0023ADC8[t->act[2]](t);
}

/* Sets the actor's control value to 5 and its flags, clears its target and runs the handler for its current phase. */
void dispatch_persisted_integer_position(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023ADD0[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_target_chase_motion_46(Thing *t) {
    D_0023ADD8[t->act[2]](t);
}

/* Sets a control bit on the actor and runs the handler for its current phase. */
void dispatch_paired_target_alignment(Thing *t) {
    t->unk54A |= 0x5;
    jtbl_006E5410[t->act[2]](t);
}

/* Sets the actor's control value to 5 and its flags, clears its target and runs the handler for its current phase. */
void dispatch_motion_33_target_hold(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023ADE8[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_motion_five_chase(Thing *t) {
    D_0023ADF0[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void dispatch_motion_47_reaction(Thing *t) {
    D_0023AE08[t->act[2]](t);
}

/* Sets the actor's control value to 13, clears its target and runs the handler for its current phase. */
void dispatch_motion_73_finish(Thing *t) {
    t->unk54A = 0xD;
    t->unk32 = 0xFF;
    D_0023AE10[t->act[2]](t);
}

/* Sets the actor's control value to 31 and its flags, clears its target and runs the handler for its current
   phase. */
void dispatch_timed_motion_zero_hiding_bank(Thing *t) {
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023AE20[t->act[2]](t);
}

/* Runs the handler for the actor's current substate. */
void dispatch_idle_wander_secondary(Thing *t) {
    D_0023B020[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00695640(Thing *t) {
    D_0023B050[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00697360(Thing *t) {
    D_0023B068[t->act[1]](t);
}

/* Hides the actor, sets its flags, clears its target and runs the handler for its current phase. */
void tick_actor_6edec0_primary_one_secondary(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->visible = 0;
    D_0023B270[t->act[2]](t);
}

/* Hides the actor, sets its flags, clears its target and runs the handler for its current phase. */
void tick_actor_6edec0_primary_one_states(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->visible = 0;
    D_0023B278[t->act[2]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006BBAA0(Thing *t) {
    D_0023B254[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006BBAD0(Thing *t) {
    D_0023B258[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006CC9C0(Thing *t) {
    D_0023B390[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006CCBC0(Thing *t) {
    D_0023B398[t->act[1]](t);
}
