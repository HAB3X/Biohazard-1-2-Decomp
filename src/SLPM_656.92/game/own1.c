/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */

#include "common.h"
#include "gamedecl.h"

extern u8 D_003967D0[];
extern u8 D_003FFCA0[];
extern u8 D_00476DD0[];
extern s32 D_0048AE20[];
extern s32 D_0048AE30[];
extern s32 D_0048AE50[];
extern s32 D_0048AE70[];
extern s32 D_00718824[];
extern u8 D_00760631[];

s32 get_session_mode_byte();
s32 is_session_submode_1_or_2();
s32 is_locally_controlled_actor(void *);
s32 clear_pose_work_active_and_render_flags_then_return_pool_record();
s32 func_0055FD20();
s32 ItemPlace_Restore(s16);
s32 func_00562600();
s32 ItemPlace_Take(s16);
s32 ItemPlace_Show(s16);
s32 func_0056A380();
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate(void *, s8);
s32 build_up_alignment_quaternion_for_one_or_two_modes_candidate(u8 *, u8 *, s8);
s32 test_actor_inventory_resource_predicate_by_selector_candidate(s32, s32);
s32 install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(s32, s32, s32, u8);
s32 func_0058A830(s32, u16, void *);
s32 func_0058D640();
void *func_005B2910();
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(s32);
s32 pack_actor_health_d14_and_ba0_status(s32);
s32 pack_actor_health_d14(s32);
s32 pack_actor_health_d14_and_ba0_hundred(s32);
s32 func_005D98B0();
s32 func_005FCB30();
s32 func_005FD3D0(u8 *);
s32 func_0062ECA0(u8 *);
void *func_00634C00(s32, s32);
s32 Char_SaveStart();
s32 serialize_actor_state_message_candidate(void *, s32);
s32 func_00659200();
s32 RoomLightSet_Select(u8);
s32 RoomLightSet_LightOn(u8);
s32 RoomLightSet_LightOff(u8);
s32 pad0_is_dualshock2();
s32 func_1D6FA0(s32);
s32 func_1D6FE0(s32);
s32 memset(s32 *, s32, s32);
void func_0054D5E0(void *arg0);
void func_0054D650(void *arg0);
s32 func_0054D890(void);
void func_00554250(void *arg0);
void func_00558140(void *arg0);
void func_0055B810(void *arg0);
void func_0055B860(void *arg0);
void func_0055FCE0(void *arg0);
void func_005625B0(void *arg0, u8 arg1, u8 arg2);
void func_00562DE0(void *arg0);
void func_0056A330(void *arg0, u8 arg1, u8 arg2);
void func_00583B00(void *arg0);
s32 func_00587A50(void *arg0, void *arg1);
void func_0058A460(s32 arg0);
void func_0058D5F0(void *arg0, u8 arg1, u8 arg2);
void func_0058DD90(void *arg0);
void func_0059BC20(void *arg0);
void func_0059C0B0(void *arg0);
void func_005B27F0(f32 arg0);
void func_005BA600(void *arg0);
void func_005BD6A0(void *arg0);
s32 func_005CB440(void *arg0, void *arg1);
s32 func_005CB4F0(void *arg0, void *arg1);
s32 func_005CC6C0(void *arg0, void *arg1);
s32 func_005CC760(void *arg0, void *arg1);
s32 func_005CC800(void *arg0, void *arg1);
s32 func_005CC9D0(void *arg0, void *arg1);
s32 func_005CD590(void *arg0, s32 arg1);
s32 func_005CD640(void *arg0, s32 arg1);
s32 func_005CD6F0(void *arg0, s32 arg1);
s32 func_005CD7A0(void *arg0, s32 arg1);
s32 func_005CDCE0(void *arg0, void *arg1);
void func_005CE8C0(void);
void func_005CED20(void);
s8 func_005CF300(void);
void func_005D9860(void *arg0, u8 arg1, u8 arg2);
void func_005DAA80(void *arg0);
void func_005DFD30(void *arg0);
void func_005E4B40(void *arg0);
void func_005E73F0(void *arg0);
void func_005E7450(void *arg0);
s32 func_005E9AC0(void *arg0);
void func_005E9BF0(void *arg0);
void func_005EA0B0(void *arg0);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(void *arg0, u8 arg1, u8 arg2);
void func_005FFA60(u8 *arg0);
void func_005FFBC0(void *arg0);
void func_00601460(void *arg0);
void func_006014B0(void *arg0);
void func_00601730(void *arg0);
void func_00601860(void *arg0);
void func_00601940(void *arg0);
void func_00601990(void *arg0);
void func_00601A00(void *arg0);
void func_00601B90(void *arg0);
void func_00601BB0(void *arg0);
void func_00601C10(void *arg0);
void func_00601CC0(void *arg0);
void func_00615C90(void *arg0);
void func_00627AC0(void *arg0, s16 arg1);
void func_00630E60(u8 *arg0);
void func_00630FE0(void *arg0);
void func_00635240(void *arg0);
void func_0063A420(void *arg0);
void func_0063AAE0(void *arg0);
void *func_0063E0D0(s32 arg0);
void func_006538F0(void *arg0);
void func_00653E60(void *arg0);
void func_006590A0(void *arg0, u8 arg1, u8 arg2);
void func_0065B640(void *arg0);
void func_0065F590(s32 arg0, s8 arg1, s8 arg2);
void func_0065FDB0(void);
void func_0066B3A0(void *arg0);
s32 func_0066CAD0(u8 *arg0);
s32 func_0066CAF0(u8 *arg0);
s32 func_0066CB10(u8 *arg0);
s32 func_0066CB70(s16 *arg0);
s32 func_0066CB90(s16 *arg0);
s32 func_0066CBB0(s16 *arg0);

/* Puts the actor in action 1, substate 0xDA, saves its start state and publishes the change. */
void func_0054D5E0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(u8 *)((u8 *)arg0 + 9) = 0xDA;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Puts the actor in action 1, substate 0xDC, saves its start state and publishes the change. */
void func_0054D650(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(u8 *)((u8 *)arg0 + 9) = 0xDC;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Returns 0. */
s32 func_0054D890(void) {
    return 0;
}

/* Counts down an effect's timer and, when it runs out or the effect is flagged, flags it as done and returns its
   pool record. */
void func_00554250(void *arg0) {
    s16 temp_v1;

    if ((*(u8 *)((u8 *)arg0 + 0x116) != 0) || (temp_v1 = *(s16 *)((u8 *)arg0 + 0xC) - 1,
                                               *(s16 *)((u8 *)arg0 + 0xC) = temp_v1, (((s16)((s32)temp_v1)) <= 0))) {
        *(u8 *)((u8 *)arg0 + 0x115) = (u8)(*(u8 *)((u8 *)arg0 + 0x115) | 1);
        clear_pose_work_active_and_render_flags_then_return_pool_record();
    }
}

/* Puts the actor in action 1, substate 0xCE, saves its start state and publishes the change. */
void func_00558140(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(u8 *)((u8 *)arg0 + 9) = 0xCE;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Puts the actor in action 1, substate 0xC2, saves its start state and publishes the change. */
void func_0055B810(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(u8 *)((u8 *)arg0 + 9) = 0xC2;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Puts the actor in action 1, substate 0xC3, saves its start state and publishes the change. */
void func_0055B860(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(u8 *)((u8 *)arg0 + 9) = 0xC3;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Counts down a timer and, when it runs out, sets the actor's state to 2 and runs the next step. */
void func_0055FCE0(void *arg0) {
    s16 temp_v1;

    temp_v1 = *(s16 *)((u8 *)arg0 + 0xC) - 1;
    *(s16 *)((u8 *)arg0 + 0xC) = temp_v1;
    if (((s16)((s32)temp_v1)) < 0) {
        *(s8 *)((u8 *)arg0 + 8) = 2;
        *(s8 *)((u8 *)arg0 + 1) = 1;
        func_0055FD20();
    }
}

/* Saves the actor's action, switches to the given action and substate, clears its counters and sets a flag byte to
   0x18. */
void func_005625B0(void *arg0, u8 arg1, u8 arg2) {
    *(u8 *)((u8 *)arg0 + 0xBFC) = (u8)*(u8 *)((u8 *)arg0 + 8);
    *(u8 *)((u8 *)arg0 + 0xBFD) = (u8)*(u8 *)((u8 *)arg0 + 9);
    *(u8 *)((u8 *)arg0 + 8) = arg1;
    *(u8 *)((u8 *)arg0 + 9) = arg2;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    func_00562600();
    *(s8 *)((u8 *)arg0 + 0xC54) = 0x18;
}

/* Clears the actor's first state byte. */
void func_00562DE0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
}

/* Saves the actor's action, switches to the given action and substate, clears its counters and sets a flag byte to
   0x18. */
void func_0056A330(void *arg0, u8 arg1, u8 arg2) {
    *(u8 *)((u8 *)arg0 + 0xBFC) = (u8)*(u8 *)((u8 *)arg0 + 8);
    *(u8 *)((u8 *)arg0 + 0xBFD) = (u8)*(u8 *)((u8 *)arg0 + 9);
    *(u8 *)((u8 *)arg0 + 8) = arg1;
    *(u8 *)((u8 *)arg0 + 9) = arg2;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    func_0056A380();
    *(s8 *)((u8 *)arg0 + 0xC54) = 0x18;
}

/* Puts the actor in action 1, substate 7. */
void func_00583B00(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 7;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Swaps one halfword between two actors. */
s32 func_00587A50(void *arg0, void *arg1) {
    s16 temp_a2;

    temp_a2 = *(s16 *)((u8 *)arg1 + 0x24);
    *(s16 *)((u8 *)arg1 + 0x24) = (s16)*(s16 *)((u8 *)arg0 + 0x24);
    *(s16 *)((u8 *)arg0 + 0x24) = temp_a2;
    return 1;
}

/* Counts down a type 0x2B01 item slot's timer and handles the slot when it reaches zero. */
void func_0058A460(s32 arg0) {
    u16 temp_a1;
    void *temp_a2;

    temp_a2 = D_003967D0 + ((arg0 & 0xFFFF) * 0x3C);
    if (*(s8 *)((u8 *)temp_a2 + 0) != 0) {
        temp_a1 = *(u16 *)((u8 *)temp_a2 + 6);
        if (temp_a1 == 0x2B01) {
            *(s16 *)((u8 *)temp_a2 + 0x24) = (s16)(*(s16 *)((u8 *)temp_a2 + 0x24) - 1);
            if (*(s16 *)((u8 *)temp_a2 + 0x24) <= 0) {
                func_0058A830(arg0 & 0xFF, temp_a1, temp_a2);
            }
        }
    }
}

/* Saves the actor's action, switches to the given action and substate, clears its counters and sets a flag byte to
   1. */
void func_0058D5F0(void *arg0, u8 arg1, u8 arg2) {
    *(u8 *)((u8 *)arg0 + 0xBFC) = (u8)*(u8 *)((u8 *)arg0 + 8);
    *(u8 *)((u8 *)arg0 + 0xBFD) = (u8)*(u8 *)((u8 *)arg0 + 9);
    *(u8 *)((u8 *)arg0 + 8) = arg1;
    *(u8 *)((u8 *)arg0 + 9) = arg2;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    func_0058D640();
    *(s8 *)((u8 *)arg0 + 0xC54) = 1;
}

/* Puts the actor in action 1, substate 7. */
void func_0058DD90(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 7;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Clears a byte of the object. */
void func_0059BC20(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0x3C) = 0;
}

/* For a locally controlled class 0 actor, queues the actor's callback record and stores the values of the object. */
void func_0059C0B0(void *arg0) {
    void *temp_s0;

    temp_s0 = *(void **)((u8 *)arg0 + 0x34);
    if ((*(u8 *)((u8 *)temp_s0 + 2) == 0) && (is_locally_controlled_actor(temp_s0) != 0)) {
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(8, 9, D_00718824[0], *(u8 *)((u8 *)temp_s0 + 3));
        *(s32 *)0x3896D0 = (s32)*(u8 *)((u8 *)arg0 + 0x44);
        *(s32 *)0x3896D4 = *(s32 *)((u8 *)arg0 + 0x40);
    }
}

/* Sets the scale of a found actor to the given value when it is not 1. */
void func_005B27F0(f32 arg0) {
    void *temp_v0;

    temp_v0 = func_005B2910();
    if ((temp_v0 != NULL) && (arg0 != 1.0f)) {
        *(f32 *)((u8 *)temp_v0 + 0xBC) = arg0;
        *(f32 *)((u8 *)temp_v0 + 0xB8) = arg0;
        *(f32 *)((u8 *)temp_v0 + 0xB4) = arg0;
        *(s16 *)((u8 *)temp_v0 + 0x23E) = 4;
    }
}

/* Puts the actor in action 1, substate 0xD. */
void func_005BA600(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0xD;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Puts the actor in action 1, substate 7. */
void func_005BD6A0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 7;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Compares a halfword at 0xD18 of an actor with a value, by the operation the script gives (equal, not equal,
   less, greater, and so on). */
s32 func_005CB440(void *arg0, void *arg1) {
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 1);
    switch (temp_v0) {
    case 0:
        return *(u16 *)((u8 *)arg1 + 0xD18) == *(s32 *)((u8 *)arg0 + 4);
    case 1:
        return *(u16 *)((u8 *)arg1 + 0xD18) != *(s32 *)((u8 *)arg0 + 4);
    case 2:
        return (s32)*(u16 *)((u8 *)arg1 + 0xD18) < *(s32 *)((u8 *)arg0 + 4);
    case 3:
        return *(s32 *)((u8 *)arg0 + 4) < (s32)*(u16 *)((u8 *)arg1 + 0xD18);
    case 4:
        return *(s32 *)((u8 *)arg0 + 4) >= (s32)*(u16 *)((u8 *)arg1 + 0xD18);
    case 5:
        return (s32)*(u16 *)((u8 *)arg1 + 0xD18) >= *(s32 *)((u8 *)arg0 + 4);
    default:
        return 0;
    }
}

/* Compares a halfword at 0xD1A of an actor with a value, by the operation the script gives. */
s32 func_005CB4F0(void *arg0, void *arg1) {
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 1);
    switch (temp_v0) {
    case 0:
        return *(u16 *)((u8 *)arg1 + 0xD1A) == *(s32 *)((u8 *)arg0 + 4);
    case 1:
        return *(u16 *)((u8 *)arg1 + 0xD1A) != *(s32 *)((u8 *)arg0 + 4);
    case 2:
        return (s32)*(u16 *)((u8 *)arg1 + 0xD1A) < *(s32 *)((u8 *)arg0 + 4);
    case 3:
        return *(s32 *)((u8 *)arg0 + 4) < (s32)*(u16 *)((u8 *)arg1 + 0xD1A);
    case 4:
        return *(s32 *)((u8 *)arg0 + 4) >= (s32)*(u16 *)((u8 *)arg1 + 0xD1A);
    case 5:
        return (s32)*(u16 *)((u8 *)arg1 + 0xD1A) >= *(s32 *)((u8 *)arg0 + 4);
    default:
        return 0;
    }
}

/* Compares a timer word at 0xD2C of an actor (in seconds) with a value, by the operation the script gives. */
s32 func_005CC6C0(void *arg0, void *arg1) {
    u32 temp_lo;
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 1);
    temp_lo = (u32)*(u32 *)((u8 *)arg1 + 0xD2C) / 60U;
    switch (temp_v0) {
    case 0:
        return temp_lo == *(u32 *)((u8 *)arg0 + 4);
    case 1:
        return temp_lo != *(u32 *)((u8 *)arg0 + 4);
    case 2:
        return temp_lo < (u32)*(u32 *)((u8 *)arg0 + 4);
    case 3:
        return (u32)*(u32 *)((u8 *)arg0 + 4) < temp_lo;
    case 4:
        return (u32)*(u32 *)((u8 *)arg0 + 4) >= temp_lo;
    case 5:
        return temp_lo >= (u32)*(u32 *)((u8 *)arg0 + 4);
    default:
        return 0;
    }
}

/* Compares a timer word at 0xD30 of an actor (in seconds) with a value, by the operation the script gives. */
s32 func_005CC760(void *arg0, void *arg1) {
    u32 temp_lo;
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 1);
    temp_lo = (u32)*(u32 *)((u8 *)arg1 + 0xD30) / 60U;
    switch (temp_v0) {
    case 0:
        return temp_lo == *(u32 *)((u8 *)arg0 + 4);
    case 1:
        return temp_lo != *(u32 *)((u8 *)arg0 + 4);
    case 2:
        return temp_lo < (u32)*(u32 *)((u8 *)arg0 + 4);
    case 3:
        return (u32)*(u32 *)((u8 *)arg0 + 4) < temp_lo;
    case 4:
        return (u32)*(u32 *)((u8 *)arg0 + 4) >= temp_lo;
    case 5:
        return temp_lo >= (u32)*(u32 *)((u8 *)arg0 + 4);
    default:
        return 0;
    }
}

/* Compares an entry's id with the actor's value, either for equal or for different, depending on the entry's flag. */
s32 func_005CC800(void *arg0, void *arg1) {
    if (*(s32 *)((u8 *)arg0 + 4) != 0) {
        return *(u16 *)((u8 *)arg0 + 2) == *(u8 *)((u8 *)arg1 + 0x54B);
    }
    return *(u16 *)((u8 *)arg0 + 2) != *(u8 *)((u8 *)arg1 + 0x54B);
}

/* Compares a halfword at 0xD34 of an actor with a value, by the operation the script gives. */
s32 func_005CC9D0(void *arg0, void *arg1) {
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 1);
    switch (temp_v0) {
    case 0:
        return *(u16 *)((u8 *)arg1 + 0xD34) == *(s32 *)((u8 *)arg0 + 4);
    case 1:
        return *(u16 *)((u8 *)arg1 + 0xD34) != *(s32 *)((u8 *)arg0 + 4);
    case 2:
        return (s32)*(u16 *)((u8 *)arg1 + 0xD34) < *(s32 *)((u8 *)arg0 + 4);
    case 3:
        return *(s32 *)((u8 *)arg0 + 4) < (s32)*(u16 *)((u8 *)arg1 + 0xD34);
    case 4:
        return *(s32 *)((u8 *)arg0 + 4) >= (s32)*(u16 *)((u8 *)arg1 + 0xD34);
    case 5:
        return (s32)*(u16 *)((u8 *)arg1 + 0xD34) >= *(s32 *)((u8 *)arg0 + 4);
    default:
        return 0;
    }
}

/* Tells whether a value packed from the actor's health, status and inventory flags equals the value the script
   gives. */
s32 func_005CD590(void *arg0, s32 arg1) {
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 var_v0;
    s32 temp_s0;

    temp_s0 = (s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 2));
    temp_s0_2 = temp_s0 | ((s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 3)));
    temp_s0_3 = temp_s0_2 | ((s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 4)));
    var_v0 = pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(arg1);
    if (temp_s0_3 != 0) {
        var_v0 |= 0x40;
    }
    if (*(s32 *)((u8 *)arg0 + 4) == var_v0) {
        return 1;
    }
    return 0;
}

/* Tells whether a value packed from the actor's health and status plus an inventory flag equals the value the
   script gives. */
s32 func_005CD640(void *arg0, s32 arg1) {
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 var_v0;
    s32 temp_s0;

    temp_s0 = (s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 2));
    temp_s0_2 = temp_s0 | ((s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 3)));
    temp_s0_3 = temp_s0_2 | ((s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 4)));
    var_v0 = pack_actor_health_d14_and_ba0_status(arg1);
    if (temp_s0_3 != 0) {
        var_v0 |= 0x40;
    }
    if (*(s32 *)((u8 *)arg0 + 4) == var_v0) {
        return 1;
    }
    return 0;
}

/* Tells whether a value packed from the actor's health plus an inventory flag equals the value the script gives. */
s32 func_005CD6F0(void *arg0, s32 arg1) {
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 var_v0;
    s32 temp_s0;

    temp_s0 = (s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 2));
    temp_s0_2 = temp_s0 | ((s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 3)));
    temp_s0_3 = temp_s0_2 | ((s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 4)));
    var_v0 = pack_actor_health_d14(arg1);
    if (temp_s0_3 != 0) {
        var_v0 |= 0x40;
    }
    if (*(s32 *)((u8 *)arg0 + 4) == var_v0) {
        return 1;
    }
    return 0;
}

/* Tells whether a value packed from the actor's health, status and a hundred-point mark plus an inventory flag
   equals the value the script gives. */
s32 func_005CD7A0(void *arg0, s32 arg1) {
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 var_v0;
    s32 temp_s0;

    temp_s0 = (s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 2));
    temp_s0_2 = temp_s0 | ((s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 3)));
    temp_s0_3 = temp_s0_2 | ((s8)(test_actor_inventory_resource_predicate_by_selector_candidate(arg1, 4)));
    var_v0 = pack_actor_health_d14_and_ba0_hundred(arg1);
    if (temp_s0_3 != 0) {
        var_v0 |= 0x40;
    }
    if (*(s32 *)((u8 *)arg0 + 4) == var_v0) {
        return 1;
    }
    return 0;
}

/* Compares a global halfword with the script's value (equal or not equal), unless the actor is a class 0 actor
   flagged as skipped. */
s32 func_005CDCE0(void *arg0, void *arg1) {
    s32 var_v0;
    u16 temp_v1;

    temp_v1 = *(u16 *)0x3B31FC;
    var_v0 = 0;
    if (temp_v1 != 0) {
        if ((*(u8 *)((u8 *)arg1 + 2) == 0) && (*(u8 *)((u8 *)arg1 + 0xBB4) != 0)) {
            return 0;
        }
        if (*(u8 *)((u8 *)arg0 + 1) == 0) {
            return (temp_v1 & 0xFFFF) == *(s32 *)((u8 *)arg0 + 4);
        }
        var_v0 = (temp_v1 & 0xFFFF) != *(s32 *)((u8 *)arg0 + 4);
        /* Duplicate return node #7. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}

/* Sets a pointer to the next 64-byte-aligned address after the loaded block. */
void func_005CE8C0(void) {
    s32 temp_s0;

    temp_s0 = *(s32 *)0x313828;
    func_1D6FE0((temp_s0 + func_1D6FA0(temp_s0) + 0x3F) & ~0x3F);
}

/* Flips a setting when the session is not in mode 1, the setting is off and the pad is not a DualShock 2. */
void func_005CED20(void) {
    if ((get_session_mode_byte() != 1) && (*(u8 *)0x491364 == 0) && (pad0_is_dualshock2() == 0)) {
        *(u8 *)0x491364 = (u8)(*(u8 *)0x491364 ^ 1);
    }
}

/* Returns a session setting byte. */
s8 func_005CF300(void) {
    return *(s8 *)0x491346;
}

/* Saves the actor's action, switches to the given action and substate, clears its counters and sets a flag byte to
   1. */
void func_005D9860(void *arg0, u8 arg1, u8 arg2) {
    *(u8 *)((u8 *)arg0 + 0xBFC) = (u8)*(u8 *)((u8 *)arg0 + 8);
    *(u8 *)((u8 *)arg0 + 0xBFD) = (u8)*(u8 *)((u8 *)arg0 + 9);
    *(u8 *)((u8 *)arg0 + 8) = arg1;
    *(u8 *)((u8 *)arg0 + 9) = arg2;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    func_005D98B0();
    *(s8 *)((u8 *)arg0 + 0xC54) = 1;
}

/* Puts the actor in action 1, substate 0x12. */
void func_005DAA80(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0x12;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Puts the actor in action 1, substate 8. */
void func_005DFD30(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 8;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Puts the actor in action 1, substate 8. */
void func_005E4B40(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 8;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Clears the actor's first state byte. */
void func_005E73F0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
}

/* Resets the actor's state for its next life: first byte cleared, control value 0x1F, flags set and a byte set. */
void func_005E7450(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s16 *)((u8 *)arg0 + 0x546) = 0x1F;
    *(u8 *)((u8 *)arg0 + 0x32) = 0xFF;
    *(s8 *)((u8 *)arg0 + 0xBBD) = 1;
    *(s32 *)((u8 *)arg0 + 0xCB0) = (s32)(*(s32 *)((u8 *)arg0 + 0xCB0) | 0x201);
    *(s32 *)((u8 *)arg0 + 0xCB0) = (s32)(*(s32 *)((u8 *)arg0 + 0xCB0) | 8);
}

/* Tells whether the actor's slot is in state 1, once its countdown is at or below zero. */
s32 func_005E9AC0(void *arg0) {
    if (*(s16 *)((u8 *)arg0 + 0x540) > 0) {
        return 0;
    }
    return *(D_0071A074 + (*(u8 *)((u8 *)arg0 + 0xBB0) * 0x60)) == 1;
}

/* Puts the actor in action 1, substate 8. */
void func_005E9BF0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 8;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

/* Clears the actor's timer. */
void func_005EA0B0(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0xD58) = 0;
}

/* Saves the actor's action, switches to the given action and substate, clears its counters and sets a flag byte to
   7. */
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(void *arg0, u8 arg1, u8 arg2) {
    *(u8 *)((u8 *)arg0 + 0xBFC) = (u8)*(u8 *)((u8 *)arg0 + 8);
    *(u8 *)((u8 *)arg0 + 0xBFD) = (u8)*(u8 *)((u8 *)arg0 + 9);
    *(u8 *)((u8 *)arg0 + 8) = arg1;
    *(u8 *)((u8 *)arg0 + 9) = arg2;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    func_005FCB30();
    *(s8 *)((u8 *)arg0 + 0xC54) = 7;
}

/* In action 1, substate 0xC, copies the actor's position to a saved position, then aligns the actor to its ground
   normal. */
void func_005FFA60(u8 *arg0) {
    if ((*(u8 *)((u8 *)arg0 + 8) == 1) && (*(u8 *)((u8 *)arg0 + 9) == 0xC)) {
        *(f32 *)((u8 *)arg0 + 0x80) = (f32)*(f32 *)((u8 *)arg0 + 0x38);
        *(f32 *)((u8 *)arg0 + 0x84) = (f32)*(f32 *)((u8 *)arg0 + 0x3C);
        *(f32 *)((u8 *)arg0 + 0x88) = (f32)*(f32 *)((u8 *)arg0 + 0x40);
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(arg0 + 0xD30, arg0 + 0xD18, *(s8 *)((u8 *)arg0 + 0xBBB));
    func_005FD3D0(arg0);
}

/* Puts the actor in action 1, substate 0xF. */
void func_005FFBC0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0xF;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Puts the actor in action 1, substate 0x1D, saves its start state and publishes the change. */
void func_00601460(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0x1D;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Puts the actor in action 1, substate 0x1A, saves its start state and publishes the change. */
void func_006014B0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0x1A;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Puts the actor in action 1, substate 0x6B, saves its start state and publishes the change. */
void func_00601730(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0x6B;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Puts the actor in action 1, substate 0x61, saves its start state and publishes the change. */
void func_00601860(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0x61;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Puts the actor in action 1, substate 0x39, saves its start state and publishes the change. */
void func_00601940(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0x39;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Puts the actor in action 1, substate 0x7F, saves its start state and publishes the change. */
void func_00601990(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0x7F;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Sets flag 0x1000 on the actor. */
void func_00601A00(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xBB8) = (s32)(*(s32 *)((u8 *)arg0 + 0xBB8) | 0x1000);
}

/* Sets flag 0x1000 on the actor and sets a byte. */
void func_00601B90(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xBB8) = (s32)(*(s32 *)((u8 *)arg0 + 0xBB8) | 0x1000);
    *(s8 *)((u8 *)arg0 + 0xBE8) = 1;
}

/* Puts the actor in action 1, substate 0, sets a flag and sends its state to the other players. */
void func_00601BB0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    *(s32 *)((u8 *)arg0 + 0xBB8) = (s32)(*(s32 *)((u8 *)arg0 + 0xBB8) | 0x1000);
    *(s8 *)((u8 *)arg0 + 0xBE8) = 1;
    serialize_actor_state_message_candidate(arg0, 1);
}

/* Puts the actor in action 1, substate 0x41, saves its start state and publishes the change. */
void func_00601C10(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0x41;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Puts the actor in action 1, substate 0xB6, saves its start state and publishes the change. */
void func_00601CC0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(u8 *)((u8 *)arg0 + 9) = 0xB6;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 1);
}

/* Sets four bytes of the actor to 0xFF. */
void func_00615C90(void *arg0) {
    *(u8 *)((u8 *)arg0 + 0xCE6) = 0xFF;
    *(u8 *)((u8 *)arg0 + 0xCE5) = 0xFF;
    *(u8 *)((u8 *)arg0 + 0xCE4) = 0xFF;
    *(u8 *)((u8 *)arg0 + 0xCE7) = 0xFF;
}

/* Sets an effect's id and resets its scale values to 1. */
void func_00627AC0(void *arg0, s16 arg1) {
    *(s16 *)((u8 *)arg0 + 0x23A) = arg1;
    *(s32 *)((u8 *)arg0 + 0xBC) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0xB8) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0xB4) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0x214) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0x210) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0x20C) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0x208) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0x224) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0x220) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0x8C) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0x78) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0x64) = 0x3F800000;
    *(s32 *)((u8 *)arg0 + 0x50) = 0x3F800000;
}

/* In action 1, substate 0xB, copies the actor's position to a saved position, then aligns the actor to its ground
   normal. */
void func_00630E60(u8 *arg0) {
    if ((*(u8 *)((u8 *)arg0 + 8) == 1) && (*(u8 *)((u8 *)arg0 + 9) == 0xB)) {
        *(f32 *)((u8 *)arg0 + 0x80) = (f32)*(f32 *)((u8 *)arg0 + 0x38);
        *(f32 *)((u8 *)arg0 + 0x84) = (f32)*(f32 *)((u8 *)arg0 + 0x3C);
        *(f32 *)((u8 *)arg0 + 0x88) = (f32)*(f32 *)((u8 *)arg0 + 0x40);
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(arg0 + 0xD30, arg0 + 0xD18, *(s8 *)((u8 *)arg0 + 0xBBB));
    func_0062ECA0(arg0);
}

/* Puts the actor in action 1, substate 0xC. */
void func_00630FE0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0xC;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Clears the actor's counters and timers. */
void func_00635240(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0xBF2) = 0;
    *(s16 *)((u8 *)arg0 + 0xBF0) = 0;
    *(s16 *)((u8 *)arg0 + 0xBEE) = 0;
    *(s16 *)((u8 *)arg0 + 0xBEC) = 0;
    *(s8 *)((u8 *)arg0 + 0xBE9) = 0;
    *(s16 *)((u8 *)arg0 + 0xBEA) = 0;
    *(s16 *)((u8 *)arg0 + 0xC40) = 0;
    *(s32 *)((u8 *)arg0 + 0xBF8) = 0;
}

/* Clears flag 0x08000000 on the actor. */
void func_0063A420(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xBB8) = (s32)(*(s32 *)((u8 *)arg0 + 0xBB8) & 0xF7FFFFFF);
}

/* Clears a value of the actor when it is a class-0 actor. */
void func_0063AAE0(void *arg0) {
    if ((arg0 != NULL) && (*(u8 *)((u8 *)arg0 + 2) == 0)) {
        *(s32 *)((u8 *)arg0 + 0xD2C) = 0;
    }
}

/* Finds an actor from its id byte: 0xFF is none, a high bit selects the player table, otherwise the auxiliary
   actor table. */
void *func_0063E0D0(s32 arg0) {
    s32 temp_v0;
    u32 temp_a0_2;
    u8 temp_a0;
    void *var_v0;

    temp_v0 = arg0 & 0xFF;
    if (temp_v0 == 0xFF) {
        return NULL;
    }
    temp_a0_2 = temp_v0 & 0x7F;
    if (temp_v0 & 0x80) {
        if (temp_a0_2 < 8U) {
            var_v0 = D_00476DD0 + (temp_a0_2 * 0x1100);
        } else {
            var_v0 = func_00634C00(temp_a0_2 - 8, 0xFF);
        }
        return var_v0;
    }
    temp_a0 = *(D_00760631 + (temp_a0_2 * 0x60));
    if (temp_a0 == 0xFF) {
        return NULL;
    }
    return D_003FFCA0 + (temp_a0 * 0xDB0);
}

/* Clears the actor's first state byte and sets a byte. */
void func_006538F0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s8 *)((u8 *)arg0 + 0xC9E) = 1;
}

/* Clears the actor's first state byte and sets a byte. */
void func_00653E60(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s8 *)((u8 *)arg0 + 0xC9E) = 1;
}

/* Saves the actor's action, switches to the given action and substate, clears its counters and sets a flag byte to
   1. */
void func_006590A0(void *arg0, u8 arg1, u8 arg2) {
    *(u8 *)((u8 *)arg0 + 0xBFC) = (u8)*(u8 *)((u8 *)arg0 + 8);
    *(u8 *)((u8 *)arg0 + 0xBFD) = (u8)*(u8 *)((u8 *)arg0 + 9);
    *(u8 *)((u8 *)arg0 + 8) = arg1;
    *(u8 *)((u8 *)arg0 + 9) = arg2;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    func_00659200();
    *(s8 *)((u8 *)arg0 + 0xC54) = 1;
}

/* Puts the actor in action 1, substate 0xE. */
void func_0065B640(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0xE;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* In an online session, stores two bytes in a player's record. */
void func_0065F590(s32 arg0, s8 arg1, s8 arg2) {
    void *temp_v1;

    if (is_session_submode_1_or_2() != 0) {
        temp_v1 = D_00476DD0 + ((arg0 - 1) * 0x1100);
        *(s8 *)((u8 *)temp_v1 + 0xB4C) = arg1;
        *(s8 *)((u8 *)temp_v1 + 0xB4D) = arg2;
    }
}

/* Resets four small tables to their start values. */
void func_0065FDB0(void) {
    memset(D_0048AE20, 0xFF, 0x10);
    memset(D_0048AE30, 0, 0x10);
    memset(D_0048AE70, 0, 0x10);
    memset(D_0048AE50, -1, 0x10);
}

/* In an online session, sends the actor's current action record. */
void func_0066B3A0(void *arg0) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(arg0, *(s8 *)((u8 *)arg0 + 0xC54));
    }
}

/* Script command: selects a room light set. */
s32 func_0066CAD0(u8 *arg0) {
    RoomLightSet_Select(*arg0);
    return 0;
}

/* Script command: turns a room light set on. */
s32 func_0066CAF0(u8 *arg0) {
    RoomLightSet_LightOn(*arg0);
    return 0;
}

/* Script command: turns a room light set off. */
s32 func_0066CB10(u8 *arg0) {
    RoomLightSet_LightOff(*arg0);
    return 0;
}

/* Script command: restores an item place. */
s32 func_0066CB70(s16 *arg0) {
    ItemPlace_Restore(*arg0);
    return 0;
}

/* Script command: takes an item from its place. */
s32 func_0066CB90(s16 *arg0) {
    ItemPlace_Take(*arg0);
    return 0;
}

/* Script command: shows an item in its place. */
s32 func_0066CBB0(s16 *arg0) {
    ItemPlace_Show(*arg0);
    return 0;
}
