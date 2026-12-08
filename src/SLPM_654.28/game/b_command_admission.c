/* GAME.BIN (File 1 only): the roster actors' command admission: run the room script while alive, else enter the dead or down state */

#include "common.h"
#include "thing.h"

s32 Npc_GetLifeState(void);
void admit_actor_6c_command_sequence(Thing *t);
void dispatch_actor_6d6de0_scenario16(Thing *t);
void tick_actor_6ed9c0_auxiliary_sequence(Thing *t);
void dispatch_class64_script_phases(Thing *t);
void tick_room_script_only_when_scenario_3243da_equals29(Thing *t);
void dispatch_room8_four_demo_phases(Thing *t);
void dispatch_room_one_two_script(Thing *t);
s32 tick_actor_related_record_retry_sequence_candidate(Thing *t, u8 *c);
s32 publish_zero_actor_transition_payload_candidate(u8 id);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Thing *t, s32 a);

/* Runs the NPC's script phases while it lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change. */
void classify_command_admission(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        dispatch_class64_script_phases(t);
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

/* Runs the room script while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and sends
   the change. */
void classify_command_admission_or_tick(Thing *t) {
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

/* Runs the room 8 demo phases while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change. */
void classify_command_admission_or_tick_room8(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        dispatch_room8_four_demo_phases(t);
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

/* Runs the room's script while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and sends
   the change. */
void classify_command_admission_or_tick_room(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        dispatch_room_one_two_script(t);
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

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change. */
void gate_actor_6c_command_adapter(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        admit_actor_6c_command_sequence(t);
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

/* Runs the NPC's scenario sequence while it lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change. */
void tick_actor_6d6de0_normal(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        dispatch_actor_6d6de0_scenario16(t);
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

/* Runs the NPC's auxiliary sequence while it lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change. */
void tick_actor_6ed9c0_scenario_work(Thing *t) {
    s32 life = Npc_GetLifeState();

    if (life == 0) {
        tick_actor_6ed9c0_auxiliary_sequence(t);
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
