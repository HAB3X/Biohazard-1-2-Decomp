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

void dispatch_three_cycle_motion_five_with_decaying_animation_rate(Thing *t) {
    D_0023AD70[t->act[2]](t);
}

void dispatch_short_idle_hold_with_motion_reuse_and_scaled_recheck_delay(Thing *t) {
    D_0023AD78[t->act[2]](t);
}

void dispatch_target_facing_motion_46_and_set_action_flag_one(Thing *t) {
    D_0023AD90[t->act[2]](t);
}

void dispatch_motion_61_timed_action_with_random_start_frame(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    FIELD(t, u8, VER(0xBA5, 0xBBD)) = 1;
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x201;
    jtbl_006E5320[t->act[2]](t);
}

void dispatch_program_destination_with_filtered_segment_detour(Thing *t) {
    D_0023AD98[t->act[2]](t);
}

void dispatch_destination_approach_with_rotated_dynamic_probe_override(Thing *t) {
    D_0023ADB0[t->act[2]](t);
}

void dispatch_return_to_variant_home_and_initialize_destination_xyz(Thing *t) {
    D_0023ADB8[t->act[2]](t);
}

void dispatch_continuous_route_walk_without_local_timeout(Thing *t) {
    D_0023ADC8[t->act[2]](t);
}

void dispatch_persisted_integer_position_restore_then_target_wait(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x201;
    D_0023ADD0[t->act[2]](t);
}

void dispatch_target_chase_motion_46_and_initialize_chase_goal(Thing *t) {
    D_0023ADD8[t->act[2]](t);
}

void dispatch_paired_target_alignment_and_initialize_nearest_group_eight_route_goal(Thing *t) {
    t->unk54A |= 0x5;
    jtbl_006E5410[t->act[2]](t);
}

void dispatch_motion_33_target_hold_with_forced_control_flags(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x201;
    D_0023ADE8[t->act[2]](t);
}

void dispatch_motion_five_chase_and_initialize_target_route_goal(Thing *t) {
    D_0023ADF0[t->act[2]](t);
}

void dispatch_motion_47_reaction_with_actor_mode_flag_one(Thing *t) {
    D_0023AE08[t->act[2]](t);
}

void dispatch_motion_73_finish_and_clear_stop_flag_on_entry(Thing *t) {
    t->unk54A = 0xD;
    t->unk32 = 0xFF;
    D_0023AE10[t->act[2]](t);
}

void dispatch_timed_motion_zero_hiding_bank_and_initialize_countdown(Thing *t) {
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x201;
    D_0023AE20[t->act[2]](t);
}

void dispatch_idle_wander_secondary_and_tick_random_idle_motion_candidate(Thing *t) {
    D_0023B020[t->act[1]](t);
}

void func_00695640(Thing *t) {
    D_0023B050[t->act[1]](t);
}

void func_00697360(Thing *t) {
    D_0023B068[t->act[1]](t);
}

void tick_actor_6edec0_primary_one_secondary_zero_animation_states_candidate(Thing *t) {
    t->unk32 = 0xFF;
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x209;
    t->visible = 0;
    D_0023B270[t->act[2]](t);
}

void tick_actor_6edec0_primary_one_secondary_one_delay_states_candidate(Thing *t) {
    t->unk32 = 0xFF;
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x209;
    t->visible = 0;
    D_0023B278[t->act[2]](t);
}

void func_006BBAA0(Thing *t) {
    D_0023B254[t->act[1]](t);
}

void func_006BBAD0(Thing *t) {
    D_0023B258[t->act[1]](t);
}

void func_006CC9C0(Thing *t) {
    D_0023B390[t->act[1]](t);
}

void func_006CCBC0(Thing *t) {
    D_0023B398[t->act[1]](t);
}
