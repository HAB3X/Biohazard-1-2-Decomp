/* GAME.BIN (File 1 only): the roster actors' eight-state command dispatchers (state switch, then the shared post steps) */

#include "common.h"
#include "thing.h"

void actor_6bda50_command_state_four_noop(void);
void classify_command_admission(void);
void classify_command_admission_or_tick_room8(void);
void classify_command_admission_or_tick_room(void);
void classify_command_admission_or_tick(void);
void enter_command_state_two(void);
void enter_related_command_two_enable(void);
void enter_room_route_command_two_enable(void);
void enter_scenario29_command_two_enable(void);
void func_0068FD00(void);
void func_0068FD10(void);
void func_0068FD20(void);
void func_0068FD30(void);
void func_0068FD40(void);
void func_00690800(void);
void func_00690810(void);
void func_00690820(void);
void func_00690830(void);
void func_00690840(void);
void func_00692210(void);
void func_00692220(void);
void func_00692230(void);
void func_00692240(void);
void func_00692250(void);
void func_00692ED0(void);
void func_00692EE0(void);
void func_00692EF0(void);
void func_00692F00(void);
void func_00692F10(void);
void gate_actor_6c_command_adapter(void);
void initialize_command_state_one(void);
void initialize_command_state_one_without_activation_or_phase_reset_candidate(void);
void initialize_room_route_command_state_one(void);
void initialize_room_route_command_reset(void);
void initialize_room_route_reset(void);
void set_command_state_two(void);
void tail_enter_command_625670_from_6bda50(void);
void tail_enter_command_625930_without(void);
void tail_enter_command_625c50_from_6bda50(void);
void tail_route_actor_motion_10a4_from_6bda50(void);
s32 service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Thing *t);
s32 flush_queued_actor_control_publication_candidate(Thing *t);
s32 schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Thing *t);
s32 actor_command_post_update_original_noop(Thing *t);

/* Runs the handler for the NPC's current command state, then its common updates. */
void dispatch_6c20b0_eight_command_states_and_common_post_steps_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_room_route_command_state_one();
        break;
    case 1:
        enter_room_route_command_two_enable();
        break;
    case 2:
        classify_command_admission_or_tick_room();
        break;
    case 3:
        func_0068FD20();
        break;
    case 5:
        func_0068FD00();
        break;
    case 6:
        func_0068FD10();
        break;
    case 7:
        func_0068FD30();
        break;
    case 4:
        func_0068FD40();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(t);
    flush_queued_actor_control_publication_candidate(t);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(t);
    actor_command_post_update_original_noop(t);
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void dispatch_6c2bb0_eight_command_states_and_common_post_steps_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_room_route_command_reset();
        break;
    case 1:
        enter_scenario29_command_two_enable();
        break;
    case 2:
        classify_command_admission_or_tick();
        break;
    case 3:
        func_00690820();
        break;
    case 5:
        func_00690800();
        break;
    case 6:
        func_00690810();
        break;
    case 7:
        func_00690830();
        break;
    case 4:
        func_00690840();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(t);
    flush_queued_actor_control_publication_candidate(t);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(t);
    actor_command_post_update_original_noop(t);
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void dispatch_6c45d0_eight_command_states_and_common_post_steps_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_room_route_reset();
        break;
    case 1:
        set_command_state_two();
        break;
    case 2:
        classify_command_admission_or_tick_room8();
        break;
    case 3:
        func_00692230();
        break;
    case 5:
        func_00692210();
        break;
    case 6:
        func_00692220();
        break;
    case 7:
        func_00692240();
        break;
    case 4:
        func_00692250();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(t);
    flush_queued_actor_control_publication_candidate(t);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(t);
    actor_command_post_update_original_noop(t);
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void dispatch_6c52a0_eight_command_states_and_common_post_steps_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_command_state_one_without_activation_or_phase_reset_candidate();
        break;
    case 1:
        enter_related_command_two_enable();
        break;
    case 2:
        gate_actor_6c_command_adapter();
        break;
    case 3:
        func_00692EF0();
        break;
    case 5:
        func_00692ED0();
        break;
    case 6:
        func_00692EE0();
        break;
    case 7:
        func_00692F00();
        break;
    case 4:
        func_00692F10();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(t);
    flush_queued_actor_control_publication_candidate(t);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(t);
    actor_command_post_update_original_noop(t);
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void dispatch_actor_6bda50_eight_command_states_and_common_post_steps_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_command_state_one();
        break;
    case 1:
        enter_command_state_two();
        break;
    case 2:
        classify_command_admission();
        break;
    case 3:
        tail_enter_command_625670_from_6bda50();
        break;
    case 5:
        tail_enter_command_625930_without();
        break;
    case 6:
        tail_enter_command_625c50_from_6bda50();
        break;
    case 7:
        tail_route_actor_motion_10a4_from_6bda50();
        break;
    case 4:
        actor_6bda50_command_state_four_noop();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(t);
    flush_queued_actor_control_publication_candidate(t);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(t);
    actor_command_post_update_original_noop(t);
}
