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

void dispatch_motion_b_wait_phases_with_control_value_eight(Thing *t) {
    t->unk54A = 8;
    jtbl_006E5210[t->act[2]](t);
}

void dispatch_motion_d_wait_phases_with_control_value_eight(Thing *t) {
    t->unk54A = 8;
    jtbl_006E5220[t->act[2]](t);
}

void dispatch_chase_phases_and_initialize_entry_or_loop_motion(Thing *t) {
    jtbl_006E5270[t->act[2]](t);
}

void dispatch_patrol_entry_loop_and_recheck_with_persisted_motion(Thing *t) {
    jtbl_006E5300[t->act[2]](t);
}

void dispatch_home_limited_chase_and_initialize_reused_or_entry_motion(Thing *t) {
    jtbl_006E53C0[t->act[2]](t);
}

void func_00668E30(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    jtbl_006E53D0[t->act[2]](t);
}

void func_0066C600(Thing *t) {
    t->unk54A = 13;
    FIELD(t, u8, 0xC82) = 1;
    jtbl_006E5558[t->act[2]](t);
}

void dispatch_motion_6d_half_turn_exit_and_save_target_yaw(Thing *t) {
    jtbl_006E55B0[t->act[2]](t);
}

void dispatch_motion_73_half_turn_exit_and_save_target_yaw(Thing *t) {
    jtbl_006E55E0[t->act[2]](t);
}

void func_0066E140(Thing *t) {
    jtbl_006E4B20[t->act[1]](t);
}

void dispatch_directional_interaction_bank_and_initialize_motion_four(Thing *t) {
    t->unk54A = 8;
    jtbl_006E56D0[t->act[2]](t);
}

void dispatch_actor_primary_seven_response_and_initialize_hidden_record_state_candidate(Thing *t) {
    jtbl_006E4C60[t->act[1]](t);
}

void func_0069A620(Thing *t) {
    jtbl_006FC4C0[t->act[1]](t);
}

void dispatch_actor_6d75d0_response_and_tick_variant_zero_candidate(Thing *t) {
    t->unk32 = 0xFF;
    jtbl_006FE3B0[t->unk4](t);
}

void dispatch_actor_6d75d0_recovery_and_tick_variant_zero_candidate(Thing *t) {
    t->unk32 = 0xFF;
    jtbl_006FE3C0[t->unk4](t);
}

void func_006BF7B0(Thing *t) {
    jtbl_00707AE0[t->act[1]](t);
}
