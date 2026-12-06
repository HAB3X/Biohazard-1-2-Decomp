/* GAME.BIN (File 1): small functions that do nothing, return a constant or only hand their object on to the function
   that does the work (the per-kind slots of the actor handler tables). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"

/* The NPC cycle record at 0x10A4 of an NPC (npcs.c). */
typedef struct NpcCycle NpcCycle;

void advance_face_motion_weights_and_apply_node_matrices_candidate(void);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void Npc_FollowPlayer(Npc *n);
void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void tick_actor_route_endpoint_and_room_transfer_sequence_candidate(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);
void tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate(Npc *n);
void collect_flagged_unowned_resource_positions_for_byte_group_candidate(void);
void Job_Clear(void *j);

extern u16 D_00470928[];
extern u8 D_00720BE4[];

/* (empty) */
void func_0064A660(void) {
}

void func_0064A6E0(void) {
    advance_face_motion_weights_and_apply_node_matrices_candidate();
}

s32 func_0065A0C0(void) {
    return 0;
}

s32 script_op_secondary_noop_192(void) {
    return 0;
}

void func_0066F650(Thing *t) {
    route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
}

void enter_actor_primary_one_substate_four_adapter_candidate(Thing *t) {
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 4);
}

/* (empty) */
void func_00683D40(void) {
}

void tail_follow_script_roster_target_6bcba0(Npc *n) {
    Npc_FollowPlayer(n);
}

void tail_enter_command_625930_without_selector_write_candidate(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

void tail_enter_command_625c50_from_6bda50_candidate(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

void tail_enter_command_625670_from_6bda50_candidate(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

void tail_route_actor_motion_10a4_from_6bda50_candidate(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6bda50_command_state_four_noop(Npc *n) {
}

void clear_actor_selector32_then_tail_primary_one_secondary_six_candidate(Npc *n) {
    FIELD(n, u8, 0x32) = 0xFF;
    tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate(n);
}

s32 func_0068F680(void) {
    return 0;
}

void func_0068FD00(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

void func_0068FD10(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

void func_0068FD20(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

void func_0068FD30(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_0068FD40(Npc *n) {
}

void func_00690800(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

void func_00690810(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

void func_00690820(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

void func_00690830(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_00690840(Npc *n) {
}

void func_00692210(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

void func_00692220(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

void func_00692230(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

void func_00692240(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_00692250(Npc *n) {
}

void func_00692ED0(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

void func_00692EE0(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

void func_00692EF0(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

void func_00692F00(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_00692F10(Npc *n) {
}

void actor_6d6de0_saved_transform_restore_adapter_candidate(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

void actor_6d6de0_route_transfer_adapter_candidate(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

void actor_6d6de0_command_transition_poll_adapter_candidate(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

void actor_6d6de0_related_record_retry_adapter_candidate(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6d6de0_primary_four_original_noop(Npc *n) {
}

void actor_6ed9c0_restore_saved_transform_adapter_candidate(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

void actor_6ed9c0_route_endpoint_transition_adapter_candidate(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

void actor_6ed9c0_primary_transition_adapter_candidate(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

void actor_6ed9c0_transition_work10a4_adapter_candidate(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6ed9c0_command_four_noop_candidate(Npc *n) {
}

/* (empty) */
void actor_6d75d0_variant_callback_original_noop(Npc *n) {
}

/* (empty) */
void scene_context_noop_entry_6ec9f0(void) {
}

void collect_world_resource_positions_adapter_candidate(void) {
    collect_flagged_unowned_resource_positions_for_byte_group_candidate();
}

void clear_actor_category_two_record_adapter(void *j) {
    Job_Clear(j);
}

/* (empty) */
void func_006CCBA0(void) {
}

/* (empty) */
void func_006CCBB0(void) {
}

s32 return_zero_o2_terminal_adapter(void) {
    return 0;
}

s32 script_op_store_global_halfword_49f788(u32 *args) {
    D_00470928[0] = args[0];
    return 0;
}

void enter_actor_twenty_step_pose_correction_primary_state(Thing *t) {
    t->act[0] = 6;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

void set_actor_primary_one_substate_seventeen_without_phase_reset_candidate(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x17;
}

void set_actor_primary_one_substate_twenty_five_and_phase_zero_candidate(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x25;
    t->act[2] = 0;
}

s32 test_actor_signed_fcc_equals_zero(Npc *n) {
    /* match: `!(x != 0)` gives the original's sltu/xori; `x == 0` gives sltiu. */
    return !(FIELD(n, s8, 0xFCC) != 0);
}

void enter_command_state_two_and_tail_route_actor_motion_candidate(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

void enter_room_route_command_two_enable_visibility_and_tick_related_retry_candidate(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

void enter_scenario29_command_two_enable_visibility_and_tick_related_retry_candidate(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

void enter_related_command_two_enable_visibility_and_tick_retry_work_candidate(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

void start_actor_6d6de0_related_record_retry_candidate(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

void enter_actor_6ed9c0_command_two_and_tick_transition_candidate(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

void enter_primary_five_saved_state_interpolation_candidate(Thing *t) {
    t->act[0] = 5;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

void set_command_state_two_and_activate_without_motion_route_call(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
}

void initialize_actor_6d75d0_variant_two_flag_id_candidate(u8 *o) {
    FIELD(o, u8, 0x1) = 1;
    FIELD(o, u8, 0x553) = 0;
    FIELD(o, u8, 0xBB5) = 0x2C;
}

s32 func_006AE410(void) {
    return D_00720BE4[0] - 1;
}

void func_006BF790(u8 *o) {
    FIELD(o, u8, 0x1) = 0;
    FIELD(o, s16, 0x54A) = 0xF;
    FIELD(o, u8, 0x32) = 0xFF;
}

s32 func_006C4DA0(u8 *o) {
    return (FIELD(o, u8, 0x143) & 0x40) != 0;
}
