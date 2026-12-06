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

void func_00656C80(Thing *t) {
    jtbl_006E0520[t->act[1]](t);
}

void func_00665A20(Thing *t) {
    jtbl_006E5200[t->act[2]](t);
}

void func_00666F90(Thing *t) {
    jtbl_006E5310[t->act[2]](t);
}

void dispatch_target_heading_detour_and_motion_alignment_phases(Thing *t) {
    jtbl_006E5340[t->act[2]](t);
}

void dispatch_probe_interaction_alignment_and_motion_sequence(Thing *t) {
    jtbl_006E5360[t->act[2]](t);
}

void dispatch_motion_33_cycle_wait_and_recheck(Thing *t) {
    jtbl_006E53E8[t->act[2]](t);
}

void dispatch_slow_turn_route_walk_with_motion_a(Thing *t) {
    jtbl_006E53F8[t->act[2]](t);
}

void dispatch_motion_3c_turn_sequence_and_save_target_yaw(Thing *t) {
    jtbl_006E5518[t->act[2]](t);
}

void dispatch_target_half_turn_reaction_and_choose_back_or_front_motion_path(Thing *t) {
    jtbl_006E5530[t->act[2]](t);
}

void dispatch_falling_motion_24_with_descriptor_53_and_initial_speed_minus_twelve(Thing *t) {
    t->unk54A = 44;
    FIELD(t, u8, VER(0xBA5, 0xBBD)) = 1;
    t->unk32 = 0xFF;
    jtbl_006E55C8[t->act[2]](t);
}

void func_00673C10(Thing *t) {
    jtbl_006E4C40[t->act[1]](t);
}

void func_0068C840(Thing *t) {
    jtbl_006FB890[t->act[1]](t);
}

void dispatch_primary_two_and_tick_motion_c_to_selected_action_candidate(Thing *t) {
    jtbl_006FB8B0[t->act[1]](t);
}

void dispatch_actor_6d_primary_two_and_descriptor_nine_response_candidate(Thing *t) {
    jtbl_006FD110[t->act[1]](t);
}

void func_006BB400(Thing *t) {
    jtbl_006FFFB8[t->act[2]](t);
}
