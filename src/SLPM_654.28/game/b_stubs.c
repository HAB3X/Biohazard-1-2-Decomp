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
void collect_unowned_flagged_item_positions(void);
void Job_Clear(void *j);

extern u16 D_00470928[];
extern u8 D_00720BE4[];

/* (empty) */
void func_0064A660(void) {
}

/* Calls advance_face_motion_weights_and_apply_node_matrices_candidate. */
void func_0064A6E0(void) {
    advance_face_motion_weights_and_apply_node_matrices_candidate();
}

/* Returns 0. */
s32 func_0065A0C0(void) {
    return 0;
}

/* Returns 0. */
s32 script_op_secondary_noop_192(void) {
    return 0;
}

/* Calls route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260 with its
   arguments. */
void func_0066F650(Thing *t) {
    route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
}

/* Puts the actor in action 1, substate 4. */
void enter_actor_primary_one_substate_four(Thing *t) {
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 4);
}

/* (empty) */
void func_00683D40(void) {
}

/* Calls Npc_FollowPlayer with its arguments. */
void tail_follow_script_roster_target_6bcba0(Npc *n) {
    Npc_FollowPlayer(n);
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void tail_enter_command_625930_without(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void tail_enter_command_625c50_from_6bda50(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void tail_enter_command_625670_from_6bda50(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void tail_route_actor_motion_10a4_from_6bda50(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6bda50_command_state_four_noop(Npc *n) {
}

/* Clears the actor's selector byte and runs its motion step. */
void clear_actor_selector32(Npc *n) {
    FIELD(n, u8, 0x32) = 0xFF;
    tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate(n);
}

/* Returns 0. */
s32 func_0068F680(void) {
    return 0;
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void func_0068FD00(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void func_0068FD10(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void func_0068FD20(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void func_0068FD30(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_0068FD40(Npc *n) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void func_00690800(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void func_00690810(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void func_00690820(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void func_00690830(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_00690840(Npc *n) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void func_00692210(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void func_00692220(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void func_00692230(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void func_00692240(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_00692250(Npc *n) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void func_00692ED0(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void func_00692EE0(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void func_00692EF0(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void func_00692F00(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_00692F10(Npc *n) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void actor_6d6de0_saved_transform_restore(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void actor_6d6de0_route_transfer_adapter(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void actor_6d6de0_command_transition_poll(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void actor_6d6de0_related_record_retry(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6d6de0_primary_four_original_noop(Npc *n) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void actor_6ed9c0_restore_saved_transform(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void actor_6ed9c0_route_endpoint_transition(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void actor_6ed9c0_primary_transition_adapter(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void actor_6ed9c0_transition_work10a4_adapter(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6ed9c0_command_four_noop(Npc *n) {
}

/* (empty) */
void actor_6d75d0_variant_callback_original(Npc *n) {
}

/* (empty) */
void scene_context_noop_entry_6ec9f0(void) {
}

/* Calls collect_unowned_flagged_item_positions. */
void collect_world_resource_positions_adapter(void) {
    collect_unowned_flagged_item_positions();
}

/* Calls Job_Clear with its arguments. */
void clear_actor_category_two_record_adapter(void *j) {
    Job_Clear(j);
}

/* (empty) */
void func_006CCBA0(void) {
}

/* (empty) */
void func_006CCBB0(void) {
}

/* Returns 0. */
s32 return_zero_o2_terminal_adapter(void) {
    return 0;
}

/* Script command: stores its first argument in a global halfword; returns 0. */
s32 script_op_store_global_halfword_49f788(u32 *args) {
    D_00470928[0] = args[0];
    return 0;
}

/* Puts the actor in action 6, substate 0. */
void enter_actor_twenty_step_pose_correction(Thing *t) {
    t->act[0] = 6;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Puts the actor in action 1, substate 0x17. */
void set_actor_primary_one_substate_seventeen(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x17;
}

/* Puts the actor in action 1, substate 0x25 and clears its step. */
void set_actor_primary_one_substate_twenty(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x25;
    t->act[2] = 0;
}

/* Tells whether the NPC's byte at 0xFCC is zero. */
s32 test_actor_signed_fcc_equals_zero(Npc *n) {
    /* match: `!(x != 0)` gives the original's sltu/xori; `x == 0` gives sltiu. */
    return !(FIELD(n, s8, 0xFCC) != 0);
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_command_state_two(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_room_route_command_two_enable(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_scenario29_command_two_enable(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_related_command_two_enable(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void start_actor_6d6de0_related_record_retry(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_actor_6ed9c0_command_two(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Puts the actor in action 5, substate 0. */
void enter_primary_five_saved_state(Thing *t) {
    t->act[0] = 5;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Sets the NPC's command state to 2 and shows it. */
void set_command_state_two(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
}

/* Shows the actor and sets two of its bytes for its second variant. */
void initialize_actor_6d75d0_variant_two_flag(u8 *o) {
    FIELD(o, u8, 0x1) = 1;
    FIELD(o, u8, 0x553) = 0;
    FIELD(o, u8, 0xBB5) = 0x2C;
}

/* Returns a counter minus one. */
s32 func_006AE410(void) {
    return D_00720BE4[0] - 1;
}

/* Hides the actor and sets its flags and selector. */
void func_006BF790(u8 *o) {
    FIELD(o, u8, 0x1) = 0;
    FIELD(o, s16, 0x54A) = 0xF;
    FIELD(o, u8, 0x32) = 0xFF;
}

/* Tells whether bit 0x40 of the actor's byte at 0x143 is set. */
s32 func_006C4DA0(u8 *o) {
    return (FIELD(o, u8, 0x143) & 0x40) != 0;
}
