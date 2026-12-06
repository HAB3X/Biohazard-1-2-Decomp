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

void dispatch_positive_direction_turn_with_motion_b_or_c(Thing *t) {
    t->unk54A = 8;
    D_0023AD80[t->act[2]](t);
}

void dispatch_negative_direction_turn_with_motion_d_or_e(Thing *t) {
    t->unk54A = 8;
    D_0023AD88[t->act[2]](t);
}

void dispatch_positive_destination_turn_with_segment_detour_and_clip_choice(Thing *t) {
    t->unk54A = 8;
    D_0023ADA0[t->act[2]](t);
}

void dispatch_negative_destination_turn_with_segment_detour_and_clip_choice(Thing *t) {
    t->unk54A = 8;
    D_0023ADA8[t->act[2]](t);
}

void func_00668BC0(Thing *t) {
    D_0023ADC0[t->act[2]](t);
}

void dispatch_motion_33_wait_and_initialize_clip_only(Thing *t) {
    D_0023ADE0[t->act[2]](t);
}

void dispatch_motion_33_countdown_and_initialize_clip_activation(Thing *t) {
    D_0023ADF8[t->act[2]](t);
}

void dispatch_motion_3d_reaction_and_clear_signal_stop_flags(Thing *t) {
    D_0023AE00[t->act[2]](t);
}

void dispatch_proxy_guard_bank_and_initialize_motion_zero(Thing *t) {
    D_0023AE28[t->act[2]](t);
}

void dispatch_roster_interaction_bank_and_place_actor_with_random_lateral_offset(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x201;
    jtbl_006E5700[t->act[2]](t);
}

void dispatch_two_phase_actor_interaction_pose_and_incline_wait_candidate(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x201;
    D_0023AE30[t->act[2]](t);
}

void dispatch_actor_eight_phase_interaction_position_probe_and_motion_sequence_candidate(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x201;
    jtbl_006E5720[t->act[2]](t);
}

void func_0069AC90(Thing *t) {
    FIELD(t, u8, 0xBA5) = 1;
    t->unk54A |= 0x4;
    jtbl_006FC4D0[t->act[1]](t);
}

void func_006BEE60(Thing *t) {
    D_0023B298[t->act[1]](t);
}

void func_006C2B20(Thing *t) {
    D_0023B2A0[t->act[1]](t);
}

void func_006C3480(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x201;
    jtbl_00707B38[t->act[1]](t);
}

void func_006CCA20(Thing *t) {
    D_0023B394[t->act[1]](t);
}
