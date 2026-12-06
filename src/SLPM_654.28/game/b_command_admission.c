/* GAME.BIN (File 1 only): the roster actors' command admission: run the room script while alive, else enter the dead or down state */

#include "common.h"
#include "thing.h"

s32 Npc_GetLifeState(void);
void admit_actor_6c_command_sequence_in_selected_scenario_and_record_ids_candidate(Thing *t);
void dispatch_actor_6d6de0_scenario16_sequence_candidate(Thing *t);
void tick_actor_6ed9c0_auxiliary_sequence_only_in_scenario_1c_candidate(Thing *t);
void dispatch_class64_script_phases_or_generic_114c_action_candidate(Thing *t);
void tick_room_script_only_when_scenario_3243da_equals29(Thing *t);
void dispatch_room8_four_demo_phases_or_room_b_waypoint_cycle_candidate(Thing *t);
void dispatch_room_one_two_script_by_phase_1150_candidate(Thing *t);
s32 tick_actor_related_record_retry_sequence_candidate(Thing *t, u8 *c);
s32 publish_zero_actor_transition_payload_candidate(u8 id);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Thing *t, s32 a);

void classify_command_admission_or_tick_class64_phase_script_candidate(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        dispatch_class64_script_phases_or_generic_114c_action_candidate(t);
        tick_actor_related_record_retry_sequence_candidate(t, (u8 *)t + 0x10A4);
        return;
    }
    if (life == 1) {
        FIELD(t, u8, 0xFCF) = 3;
    } else {
        FIELD(t, u8, 0xFCF) = 4;
        t->hp = 0;
        publish_zero_actor_transition_payload_candidate(FIELD(t, u8, 0xFB5));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 0);
}

void classify_command_admission_or_tick_scenario29_room_script_candidate(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        tick_room_script_only_when_scenario_3243da_equals29(t);
        tick_actor_related_record_retry_sequence_candidate(t, (u8 *)t + 0x10A4);
        return;
    }
    if (life == 1) {
        FIELD(t, u8, 0xFCF) = 3;
    } else {
        FIELD(t, u8, 0xFCF) = 4;
        t->hp = 0;
        publish_zero_actor_transition_payload_candidate(FIELD(t, u8, 0xFB5));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 0);
}

void classify_command_admission_or_tick_room8_b_demo_script_candidate(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        dispatch_room8_four_demo_phases_or_room_b_waypoint_cycle_candidate(t);
        tick_actor_related_record_retry_sequence_candidate(t, (u8 *)t + 0x10A4);
        return;
    }
    if (life == 1) {
        FIELD(t, u8, 0xFCF) = 3;
    } else {
        FIELD(t, u8, 0xFCF) = 4;
        t->hp = 0;
        publish_zero_actor_transition_payload_candidate(FIELD(t, u8, 0xFB5));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 0);
}

void classify_command_admission_or_tick_room_one_two_script_candidate(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        dispatch_room_one_two_script_by_phase_1150_candidate(t);
        tick_actor_related_record_retry_sequence_candidate(t, (u8 *)t + 0x10A4);
        return;
    }
    if (life == 1) {
        FIELD(t, u8, 0xFCF) = 3;
    } else {
        FIELD(t, u8, 0xFCF) = 4;
        t->hp = 0;
        publish_zero_actor_transition_payload_candidate(FIELD(t, u8, 0xFB5));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 0);
}

void gate_actor_6c_command_adapter_or_run_related_retry_work_candidate(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        admit_actor_6c_command_sequence_in_selected_scenario_and_record_ids_candidate(t);
        tick_actor_related_record_retry_sequence_candidate(t, (u8 *)t + 0x10A4);
        return;
    }
    if (life == 1) {
        FIELD(t, u8, 0xFCF) = 3;
    } else {
        FIELD(t, u8, 0xFCF) = 4;
        t->hp = 0;
        publish_zero_actor_transition_payload_candidate(FIELD(t, u8, 0xFB5));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 0);
}

void tick_actor_6d6de0_normal_or_command_transition_candidate(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        dispatch_actor_6d6de0_scenario16_sequence_candidate(t);
        tick_actor_related_record_retry_sequence_candidate(t, (u8 *)t + 0x10A4);
        return;
    }
    if (life == 1) {
        FIELD(t, u8, 0xFCF) = 3;
    } else {
        FIELD(t, u8, 0xFCF) = 4;
        t->hp = 0;
        publish_zero_actor_transition_payload_candidate(FIELD(t, u8, 0xFB5));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 0);
}

void tick_actor_6ed9c0_scenario_work_or_status_transition_candidate(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        tick_actor_6ed9c0_auxiliary_sequence_only_in_scenario_1c_candidate(t);
        tick_actor_related_record_retry_sequence_candidate(t, (u8 *)t + 0x10A4);
        return;
    }
    if (life == 1) {
        FIELD(t, u8, 0xFCF) = 3;
    } else {
        FIELD(t, u8, 0xFCF) = 4;
        t->hp = 0;
        publish_zero_actor_transition_payload_candidate(FIELD(t, u8, 0xFB5));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 0);
}
