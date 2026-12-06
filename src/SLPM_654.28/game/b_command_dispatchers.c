/* GAME.BIN (File 1 only): the roster actors' eight-state command dispatchers (state switch, then the shared post steps) */

#include "common.h"
#include "thing.h"

void actor_6bda50_command_state_four_noop(void);
void classify_command_admission_or_tick_class64_phase_script_candidate(void);
void classify_command_admission_or_tick_room8_b_demo_script_candidate(void);
void classify_command_admission_or_tick_room_one_two_script_candidate(void);
void classify_command_admission_or_tick_scenario29_room_script_candidate(void);
void enter_command_state_two_and_tail_route_actor_motion_candidate(void);
void enter_related_command_two_enable_visibility_and_tick_retry_work_candidate(void);
void enter_room_route_command_two_enable_visibility_and_tick_related_retry_candidate(void);
void enter_scenario29_command_two_enable_visibility_and_tick_related_retry_candidate(void);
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
void gate_actor_6c_command_adapter_or_run_related_retry_work_candidate(void);
void initialize_command_state_one_and_select_script_start_from_1040_candidate(void);
void initialize_command_state_one_without_activation_or_phase_reset_candidate(void);
void initialize_room_route_command_state_one_without_phase_reset_candidate_0068FC60(void);
void initialize_room_route_command_state_one_without_phase_reset_candidate_00690760(void);
void initialize_room_route_command_state_one_without_phase_reset_candidate_00692170(void);
void set_command_state_two_and_activate_without_motion_route_call(void);
void tail_enter_command_625670_from_6bda50_candidate(void);
void tail_enter_command_625930_without_selector_write_candidate(void);
void tail_enter_command_625c50_from_6bda50_candidate(void);
void tail_route_actor_motion_10a4_from_6bda50_candidate(void);
s32 service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Thing *t);
s32 flush_queued_actor_control_publication_candidate(Thing *t);
s32 schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Thing *t);
s32 actor_command_post_update_original_noop(Thing *t);

void dispatch_6c20b0_eight_command_states_and_common_post_steps_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_room_route_command_state_one_without_phase_reset_candidate_0068FC60();
        break;
    case 1:
        enter_room_route_command_two_enable_visibility_and_tick_related_retry_candidate();
        break;
    case 2:
        classify_command_admission_or_tick_room_one_two_script_candidate();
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

void dispatch_6c2bb0_eight_command_states_and_common_post_steps_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_room_route_command_state_one_without_phase_reset_candidate_00690760();
        break;
    case 1:
        enter_scenario29_command_two_enable_visibility_and_tick_related_retry_candidate();
        break;
    case 2:
        classify_command_admission_or_tick_scenario29_room_script_candidate();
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

void dispatch_6c45d0_eight_command_states_and_common_post_steps_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_room_route_command_state_one_without_phase_reset_candidate_00692170();
        break;
    case 1:
        set_command_state_two_and_activate_without_motion_route_call();
        break;
    case 2:
        classify_command_admission_or_tick_room8_b_demo_script_candidate();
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

void dispatch_6c52a0_eight_command_states_and_common_post_steps_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_command_state_one_without_activation_or_phase_reset_candidate();
        break;
    case 1:
        enter_related_command_two_enable_visibility_and_tick_retry_work_candidate();
        break;
    case 2:
        gate_actor_6c_command_adapter_or_run_related_retry_work_candidate();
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

void dispatch_actor_6bda50_eight_command_states_and_common_post_steps_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_command_state_one_and_select_script_start_from_1040_candidate();
        break;
    case 1:
        enter_command_state_two_and_tail_route_actor_motion_candidate();
        break;
    case 2:
        classify_command_admission_or_tick_class64_phase_script_candidate();
        break;
    case 3:
        tail_enter_command_625670_from_6bda50_candidate();
        break;
    case 5:
        tail_enter_command_625930_without_selector_write_candidate();
        break;
    case 6:
        tail_enter_command_625c50_from_6bda50_candidate();
        break;
    case 7:
        tail_route_actor_motion_10a4_from_6bda50_candidate();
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
