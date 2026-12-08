/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */

#include "common.h"
#include "gamedecl.h"

extern u8 D_00386310[];
extern u8 D_00395720[];
extern u8 D_0071A000[];
extern s16 D_0071A004[];
extern u8 D_0071A008[];

s32 f2_func_006A4C70(u8 *);
s32 request_mode0_spk_text_with_explicit_lifetime_priority_one(u16, s32);
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32, s32, s32);
s32 Job_Clear(void *);
s32 schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(void *);
s32 func_0058EB60();
s32 Npc_GetLifeState();
s32 tick_actor_related_record_retry_sequence_candidate(u8 *, u8 *);
s32 publish_zero_actor_transition_payload_candidate(u8);
s32 flush_queued_actor_control_publication_candidate(void *);
s32 actor_command_post_update_original_noop(void *);
s32 service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(void *);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(u8 *, s32);
s32 RoomObj_AddAllCollision();
s32 func_00688950(void *);
s32 initialize_actor_command_state_one_and_mark_slot_record_candidate();
s32 admit_actor_6c_command_sequence(u8 *);
s32 func_006A0A90(u8 *);
s32 func_006A4720(u8 *);
s32 dispatch_actor_6d6de0_scenario16(u8 *);
s32 func_006CA760(u8 *);
u8 *func_006EFE00();
s32 func_006F1D20();
s32 func_006F8240();
s32 func_006F8330();
s32 func_006F8340();
s32 func_006F8350();
s32 func_006F8360();
s32 func_006F8370();
s32 func_006F8380();
s32 func_00703650();
s32 func_007036D0();
s32 func_007036F0();
s32 func_00703700();
s32 func_00703710();
s32 func_00703720();
s32 func_00703730();
s32 func_00703740();
s32 func_0070DE90();
s32 func_00712E00();
s32 func_00712EB0();
s32 func_00712FA0();
s32 func_00712FB0();
s32 func_00712FC0();
s32 func_00712FD0();
s32 func_00712FE0();
s32 func_00712FF0();
s32 func_00713BB0();
s32 func_00713C90();
s32 func_00713CB0();
s32 func_00713CC0();
s32 func_00713CD0();
s32 func_00713CE0();
s32 func_00713CF0();
s32 func_00713D00();
void func_0068C460(s32 arg0);
void func_006A0A10(u8 *arg0);
void func_006A46A0(u8 *arg0);
void func_006A4BF0(u8 *arg0);
void func_006A5660(u8 *arg0);
void func_006B45B0(u8 *arg0);
void func_006CA6E0(u8 *arg0);
void func_006EA2C0(void *arg0, void *arg1);
void func_006EAFC0(void *arg0);
void func_006ED870(u8 *arg0, u8 *arg1);
u8 *func_006ED8D0(s32 arg0, u8 *arg1);
s32 func_006EF5D0(u8 *arg0, u8 *arg1);
void func_006F1CB0(void *arg0, u8 arg1, u8 arg2);
void func_006F21D0(void *arg0);
void func_006F80B0(void *arg0);
void func_006F8DE0(void *arg0);
void func_006FB020(void *arg0);
void func_006FE870(void *arg0);
void func_00703560(void *arg0);
void func_007046A0(void *arg0);
s32 func_00707E90(s32 arg0, s32 arg1);
void func_00708D80(void *arg0);
void func_00709BF0(void *arg0);
void func_0070AB70(void *arg0);
void func_0070D200(void *arg0);
void func_0070DE40(void *arg0, u8 arg1, u8 arg2);
s32 func_0070FA20(void *arg0);
void func_00710190(void *arg0);
void func_00712D10(void *arg0);
void func_00713AC0(void *arg0);
void func_00713EA0(void *arg0);

/* Returns a byte of an in-use room object's record, or 0 when it is not in use. */
u8 func_0068C420(s32 arg0) {
    void *temp_v1;

    temp_v1 = D_00395720 + ((arg0 & 0xFF) << 6);
    if (*(s8 *)((u8 *)temp_v1 + 0) == 0) {
        return 0U;
    }
    return *(u8 *)((u8 *)temp_v1 + 5);
}

/* Clears the room object's flags and counters and re-adds its collision, when it is in use. */
void func_0068C460(s32 arg0) {
    void *temp_a0;

    temp_a0 = D_00395720 + ((arg0 & 0xFF) << 6);
    if (*(s8 *)((u8 *)temp_a0 + 0) != 0) {
        *(s32 *)((u8 *)temp_a0 + 0x20) = (s32)(*(s32 *)((u8 *)temp_a0 + 0x20) & ~0x82);
        *(s8 *)((u8 *)temp_a0 + 0x1B) = 0;
        *(s8 *)((u8 *)temp_a0 + 0x1C) = 0;
        *(s8 *)((u8 *)temp_a0 + 0x27) = 0;
        *(s8 *)((u8 *)temp_a0 + 0x28) = 0;
        if ((*(s32 *)((u8 *)temp_a0 + 0x20) & 1) && (*(u8 *)((u8 *)temp_a0 + 1) == *(u16 *)0x3137BC)) {
            func_00688950(temp_a0);
        }
        RoomObj_AddAllCollision();
    }
}

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change. */
void func_006A0A10(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = Npc_GetLifeState();
    if (temp_v0 == 0) {
        func_006A0A90(arg0);
        tick_actor_related_record_retry_sequence_candidate(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        publish_zero_actor_transition_payload_candidate(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(arg0, 0);
}

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change. */
void func_006A46A0(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = Npc_GetLifeState();
    if (temp_v0 == 0) {
        func_006A4720(arg0);
        tick_actor_related_record_retry_sequence_candidate(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        publish_zero_actor_transition_payload_candidate(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(arg0, 0);
}

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change. */
void func_006A4BF0(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = Npc_GetLifeState();
    if (temp_v0 == 0) {
        f2_func_006A4C70(arg0);
        tick_actor_related_record_retry_sequence_candidate(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        publish_zero_actor_transition_payload_candidate(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(arg0, 0);
}

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change. */
void func_006A5660(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = Npc_GetLifeState();
    if (temp_v0 == 0) {
        admit_actor_6c_command_sequence(arg0);
        tick_actor_related_record_retry_sequence_candidate(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        publish_zero_actor_transition_payload_candidate(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(arg0, 0);
}

/* Runs the NPC's scenario sequence while it lives; when it is hurt or dead, sets its state and sends the change. */
void func_006B45B0(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = Npc_GetLifeState();
    if (temp_v0 == 0) {
        dispatch_actor_6d6de0_scenario16(arg0);
        tick_actor_related_record_retry_sequence_candidate(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        publish_zero_actor_transition_payload_candidate(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(arg0, 0);
}

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change. */
void func_006CA6E0(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = Npc_GetLifeState();
    if (temp_v0 == 0) {
        func_006CA760(arg0);
        tick_actor_related_record_retry_sequence_candidate(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        publish_zero_actor_transition_payload_candidate(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(arg0, 0);
}

/* Copies the actor's halfword at 0x540 into a record and a shared work value. */
void func_006EA2C0(void *arg0, void *arg1) {
    *(s16 *)((u8 *)arg1 + 0x1C) = (s16)*(s16 *)((u8 *)arg0 + 0x540);
    D_0071A004[0] = *(s16 *)((u8 *)arg0 + 0x540);
}

/* Stores the actor's height as a shared work value. */
void func_006EAFC0(void *arg0) {
    D_0071A004[0] = (s16)*(f32 *)((u8 *)arg0 + 0x38);
}

/* Copies an actor's id, four bytes and three values into the outgoing message buffer. */
void func_006ED870(u8 *arg0, u8 *arg1) {
    s32 temp_a1;
    s32 var_t0;

    var_t0 = 0;
    *(s16 *)((u8 *)arg1 + 0x1C) = (s16)*(s16 *)((u8 *)arg0 + 0x540);
    do {
        temp_a1 = var_t0 & 0xFFFF;
        var_t0 = (var_t0 + 1) & 0xFFFF;
        *(u8 *)((u8 *)((D_0071A000 + temp_a1)) + 0xA) = (u8)*(u8 *)((u8 *)((arg0 + temp_a1)) + 8);
    } while (var_t0 < 4);
    D_0071A004[0] = *(s16 *)((u8 *)arg0 + 0xC);
    D_0071A006[0] = *(s16 *)((u8 *)arg0 + 0x12);
    D_0071A008[0] = *(u8 *)((u8 *)arg0 + 0xC43);
}

/* Creates an actor and fills its four bytes and three values from a spawn record; returns it or NULL. */
u8 *func_006ED8D0(s32 arg0, u8 *arg1) {
    s32 temp_a0;
    s32 var_a2;
    u8 *temp_v0;

    temp_v0 = func_006EFE00();
    var_a2 = 0;
    if (temp_v0 == NULL) {
        return NULL;
    }
    do {
        temp_a0 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        *(u8 *)((u8 *)((temp_v0 + temp_a0)) + 8) = (u8)*(u8 *)((u8 *)((arg1 + temp_a0)) + 6);
    } while (var_a2 < 4);
    *(s16 *)((u8 *)temp_v0 + 0xC) = (s16)*(s16 *)((u8 *)arg1 + 0);
    *(s16 *)((u8 *)temp_v0 + 0x12) = (s16)*(s16 *)((u8 *)arg1 + 2);
    *(u8 *)((u8 *)temp_v0 + 0xC43) = (u8)*(u8 *)((u8 *)arg1 + 4);
    return temp_v0;
}

/* Script command: stores a byte at an index in a table. */
s32 func_006EF5D0(u8 *arg0, u8 *arg1) {
    *(D_00386310 + *arg0) = *arg1;
    return 0;
}

/* Saves the actor's action, switches to the given action and substate, clears its counters and sets a flag byte to
   1. */
void func_006F1CB0(void *arg0, u8 arg1, u8 arg2) {
    *(u8 *)((u8 *)arg0 + 0xBFC) = (u8)*(u8 *)((u8 *)arg0 + 8);
    *(u8 *)((u8 *)arg0 + 0xBFD) = (u8)*(u8 *)((u8 *)arg0 + 9);
    *(u8 *)((u8 *)arg0 + 8) = arg1;
    *(u8 *)((u8 *)arg0 + 9) = arg2;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    func_006F1D20();
    *(s8 *)((u8 *)arg0 + 0xC54) = 1;
}

/* Clears the actor's first state byte and its target. */
void func_006F21D0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(u8 *)((u8 *)arg0 + 0x32) = 0xFF;
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void func_006F80B0(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        initialize_actor_command_state_one_and_mark_slot_record_candidate();
        break;
    case 1:
        func_006F8240();
        break;
    case 2:
        func_006F8380();
        break;
    case 3:
        func_006F8350();
        break;
    case 5:
        func_006F8330();
        break;
    case 6:
        func_006F8340();
        break;
    case 7:
        func_006F8360();
        break;
    case 4:
        func_006F8370();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(arg0);
    flush_queued_actor_control_publication_candidate(arg0);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(arg0);
    actor_command_post_update_original_noop(arg0);
}

/* Sets bit 0 of the actor's control value. */
void func_006F8DE0(void *arg0) {
    *(u16 *)((u8 *)arg0 + 0x546) = (u16)(*(u16 *)((u8 *)arg0 + 0x546) | 1);
}

/* Shows a message for the job's text id and frees the job, or flags the job's state when the session says so. */
void func_006FB020(void *arg0) {
    if (func_0058EB60() != 0) {
        *(s8 *)((u8 *)arg0 + 4) = 4;
    } else {
        *(s8 *)0x491359 = 3;
    }
    request_mode0_spk_text_with_explicit_lifetime_priority_one(*(u16 *)((u8 *)arg0 + 0x68), 0x3C);
    Job_Clear(arg0);
}

/* Resets the actor's state: first byte cleared, control value 0xF and a byte cleared. */
void func_006FE870(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s16 *)((u8 *)arg0 + 0x546) = 0xF;
    *(u8 *)((u8 *)arg0 + 0x32) = 0xFF;
    *(s8 *)((u8 *)arg0 + 0xC55) = 0;
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void func_00703560(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        func_00703650();
        break;
    case 1:
        func_007036D0();
        break;
    case 2:
        func_00703740();
        break;
    case 3:
        func_00703710();
        break;
    case 5:
        func_007036F0();
        break;
    case 6:
        func_00703700();
        break;
    case 7:
        func_00703720();
        break;
    case 4:
        func_00703730();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(arg0);
    flush_queued_actor_control_publication_candidate(arg0);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(arg0);
    actor_command_post_update_original_noop(arg0);
}

/* Resets the actor's state: first byte cleared, control value 0xF and a byte cleared. */
void func_007046A0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s16 *)((u8 *)arg0 + 0x546) = 0xF;
    *(u8 *)((u8 *)arg0 + 0x32) = 0xFF;
    *(s8 *)((u8 *)arg0 + 0xC55) = 0;
}

/* Runs an interaction update step for mode 2 with a value derived from the second argument and returns 2. */
s32 func_00707E90(s32 arg0, s32 arg1) {
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, ((arg1 & 0xFF) - 0x10) & 0xFF, arg0);
    return 2;
}

/* Puts the actor in action 10, substate 0. */
void func_00708D80(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xA;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Clears the actor's first state byte. */
void func_00709BF0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
}

/* Clears the actor's first state byte. */
void func_0070AB70(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
}

/* Flags the actor's slot. */
void func_0070D200(void *arg0) {
    u8 *temp_a0;

    temp_a0 = D_0071A075 + (*(u8 *)((u8 *)arg0 + 0xBB0) * 0x60);
    *temp_a0 |= 0x10;
}

/* Saves the actor's action, switches to the given action and substate, clears its counters and sets a flag byte to
   1. */
void func_0070DE40(void *arg0, u8 arg1, u8 arg2) {
    *(u8 *)((u8 *)arg0 + 0xBFC) = (u8)*(u8 *)((u8 *)arg0 + 8);
    *(u8 *)((u8 *)arg0 + 0xBFD) = (u8)*(u8 *)((u8 *)arg0 + 9);
    *(u8 *)((u8 *)arg0 + 8) = arg1;
    *(u8 *)((u8 *)arg0 + 9) = arg2;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    func_0070DE90();
    *(s8 *)((u8 *)arg0 + 0xC54) = 1;
}

/* Tells whether the actor's x and z position is outside a fixed box. */
s32 func_0070FA20(void *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_v1;

    temp_f1 = *(f32 *)((u8 *)arg0 + 0x38);
    if (temp_f1 < (f32)0x186A) {
        return 0;
    }
    if (!(temp_f1 <= (f32)0x1AC2)) {
        return 0;
    }
    temp_f1_2 = *(f32 *)((u8 *)arg0 + 0x40);
    if (temp_f1_2 < (f32)0x1996) {
        return 0;
    }
    var_v1 = 1;
    if (temp_f1_2 <= (f32)0x1BEE) {
        var_v1 = 0;
    }
    return (s8)((var_v1 ^ 1));
}

/* Puts the actor in action 1, substate 8. */
void func_00710190(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 8;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void func_00712D10(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        func_00712E00();
        break;
    case 1:
        func_00712EB0();
        break;
    case 2:
        func_00712FF0();
        break;
    case 3:
        func_00712FC0();
        break;
    case 5:
        func_00712FA0();
        break;
    case 6:
        func_00712FB0();
        break;
    case 7:
        func_00712FD0();
        break;
    case 4:
        func_00712FE0();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(arg0);
    flush_queued_actor_control_publication_candidate(arg0);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(arg0);
    actor_command_post_update_original_noop(arg0);
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void func_00713AC0(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        func_00713BB0();
        break;
    case 1:
        func_00713C90();
        break;
    case 2:
        func_00713D00();
        break;
    case 3:
        func_00713CD0();
        break;
    case 5:
        func_00713CB0();
        break;
    case 6:
        func_00713CC0();
        break;
    case 7:
        func_00713CE0();
        break;
    case 4:
        func_00713CF0();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(arg0);
    flush_queued_actor_control_publication_candidate(arg0);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(arg0);
    actor_command_post_update_original_noop(arg0);
}

/* Clears three actor fields and adds one to its counter at 0x1168. */
void func_00713EA0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0xFEC) = 0;
    *(s32 *)((u8 *)arg0 + 0x1168) = (s32)(*(s32 *)((u8 *)arg0 + 0x1168) + 1);
    *(s8 *)((u8 *)arg0 + 0xFEE) = 0;
    *(s8 *)((u8 *)arg0 + 0xFEF) = 0;
}
