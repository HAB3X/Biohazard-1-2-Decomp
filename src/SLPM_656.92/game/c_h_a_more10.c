#include "common.h"
#include "object.h"
#include "game.h"

void Char_SaveStart(DrawObjFull *o);
s32 is_session_submode_1_or_2(void);
s32 test_registry_entity_owned_by_current_local_actor(s32 kind, u8 slot);
s32 Npc_GetLifeState(void *n);
void publish_zero_actor_transition_payload_candidate(u8 slot);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(void *o, u8 kind);
extern u8 D_006DC198[];
extern u8 D_006DC1A0[];
extern u8 D_006DC1C8[];
extern u8 D_006DC170[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
extern u8 D_006DC3C0[];
extern f32 D_00239DDC;
extern u8 D_006DC128[];
void create_actor_bound_callback_task_candidate(DrawObjFull *o, u8 a, s32 b);
extern u8 D_006DC328[];
void play_visual37_descriptorf6_at_owned_speed_then_return_base_candidate(DrawObjFull *o);
void play_descriptor2d6_with_bound_task3_and_return_base_candidate(DrawObjFull *o);
void play_descriptor2e1_then_return_base_candidate(DrawObjFull *o);
void play_descriptor2e3_turn_half_circle_and_enter_state74_candidate(DrawObjFull *o);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *o);
void play_descriptor2dd_then_enter_state74_candidate(DrawObjFull *o);
void initialize_action3b_then_play_descriptor7101a8_and_park_in_phase_three(DrawObjFull *o);

void play_visual37_descriptorf6_at_owned_speed_then_return_base_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
    } else {
        switch (o->act[2]) {
        case 0:
            o->unk54F = 0x37;
            FIELD(o, u8, 0xD14) = 1;
            Char_SaveStart(o);
            o->act[2]++;
            FIELD(o, u32, 0x4E4) = 0;
            FIELD(o, u32, 0x4E8) = 0;
            FIELD(o, u32, 0x4EC) = 0;
        case 1:
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, D_006DC3C0, 0.0f, 10.0f);
            break;
        case 2:
            if (tick_actor_animation_tracks_candidate(o, D_00239DDC) == 1) {
                o->act[2]++;
            }
            break;
        case 3:
        case 0xFF:
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
    }
}

void play_descriptor2d6_with_bound_task3_and_return_base_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC128, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        create_actor_bound_callback_task_candidate(o, FIELD(o, u8, 0xABB), 3);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void play_descriptor2e1_then_return_base_candidate(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2D;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC1A0, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void play_descriptor2e3_turn_half_circle_and_enter_state74_candidate(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2D;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC1C8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk92 += -0x8000;
        Char_StartMotionRef(o, D_006DC170, 0.0f, 0.0f);
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

void poll_actor_command_transition_and_route_primary_state_candidate(Npc *o) {
    s32 r;

    /* match: integer-address read of the step byte, so the later accesses don't share its address register */
    switch (*(s8 *)((s32)o + 0x1158)) {
    case 0:
        if (is_session_submode_1_or_2() == 1 && test_registry_entity_owned_by_current_local_actor(1, o->slot)) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 1);
        }
        FIELD(o, s8, 0x1158) += 1;
        break;
    case 1:
        r = Npc_GetLifeState(o);
        if (r == 0) {
            FIELD(o, u8, 0x1158) = 0;
            o->unkFCF = 2;
            if (!(o->unkBA0 & 0x8000000)) {
                if (o->unkFB7 != 0) {
                    o->act[0] = 0;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    o->unkFB8[0] = 0;
                }
                o->unkFB7 = 0;
                o->visible = 1;
            }
            if (is_session_submode_1_or_2() == 1 && test_registry_entity_owned_by_current_local_actor(1, o->slot)) {
                pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 1);
            }
        } else if (r == 2) {
            FIELD(o, u8, 0x1158) = 0;
            o->unkFCF = 4;
            publish_zero_actor_transition_payload_candidate(o->slot);
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 6);
        }
        break;
    }
}

void play_descriptor2dd_then_enter_state74_candidate(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2D;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC198, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[0] = 1;
            o->act[1] = 0x74;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

void initialize_action3b_then_play_descriptor7101a8_and_park_in_phase_three(DrawObjFull *o) {
    o->unk54A |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->unk31[1] = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x3B;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC328, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        break;
    }
}
