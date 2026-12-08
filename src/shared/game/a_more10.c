/* GAME.BIN: the confirmation prompt tasks (message, notification, event flag, player flag outcome), the related-actor request states and the played descriptor states of action one. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"

extern u8 D_003AEF55[];
extern s16 D_003AEF56[];
extern struct {
    u8 used;
    u8 unk1[0x197];
} D_003AEF84[];
s32 set_callback_cancel_phase_when_selected_player_control_gate_matches_candidate(u8 *j, u8 v, s32 mode);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void initialize_confirmation_selection_and_register_draw_callback_candidate(u8 *j, s8 side);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(u8 *j, s8 yes, s8 no);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);

void tick_optional_notification_prompt_flag64_and_clear_flag60_candidate(u8 *j) {
    s32 id;

    set_callback_cancel_phase_when_selected_player_control_gate_matches_candidate(j, 3, 1);
    switch ((s8)j[4]) {
    case 0:
        id = *(s32 *)(j + 0x68);
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x70), 1);
        *(s8 *)(j + 4) += 1;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);   /* the case constants 2 and 3 double as the call's arguments (a1, a2) */
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x70), 1);
        break;
    case 2:
        EvFlag_PutAsOurs(*(s32 *)(j + 0x64), 1);
    case 3:
        if (D_003AEF55[0] == *(s32 *)(j + 0x68)) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        PlayerFlag_Put(*(s32 *)(j + 0x60), 0, j[0x100]);
        Job_Clear(j);
        break;
    }
}

extern u8 D_0048BF7D[];
extern u8 D_0048C019[];
extern DrawObjFull D_00476DD0[];
s32 test_selected_player_BA0_mask20000_or_control_gate_candidate(void);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 slot, s32 a, s32 b);
s32 classify_timed_claim_slot_against_local_owner_and_sequence(s32 slot);

void tick_record_selected_transition_channel_and_completion_flag64_candidate(u8 *j) {
    DrawObjFull *p = &D_00476DD0[D_0048BF7D[0]];

    if (test_selected_player_BA0_mask20000_or_control_gate_candidate()) {
        j[4] = 2;
    } else {
        D_0048C019[0] = 3;
        p->unk31[1] = 0xFF;
    }
    switch ((s8)j[4]) {
    case 0:
        j[4] = 1;
        publish_actor_pending_interaction_code_candidate(p, 5);
        FIELD(p, u8, 0xAD4) = 2;
        request_or_release_timed_claim_slot_using_local_session_owner(*(s32 *)(j + 0x60), 1, 0x12C);
        j[3] = 2;
        break;
    case 1:
        switch (classify_timed_claim_slot_against_local_owner_and_sequence(*(s32 *)(j + 0x60))) {
        case 0:
            PlayerFlag_Put(*(s32 *)(j + 0x64), 1, j[0x100]);
        case 1:
            publish_actor_pending_interaction_code_candidate(p, 0);
            Job_Clear(j);
            break;
        case 2:
            break;
        }
        break;
    case 2:
        request_or_release_timed_claim_slot_using_local_session_owner(*(s32 *)(j + 0x60), 0, 0);
        publish_actor_pending_interaction_code_candidate(p, 0);
        Job_Clear(j);
        break;
    }
}

extern u8 D_004778A4[];
void initialize_confirmation_selection_and_register_draw_callback_candidate(u8 *j, s8 side);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(u8 *j, s8 yes, s8 no);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_mode0_spk_text_with_explicit_lifetime_priority_one(u16 msg, s32 a);

void tick_message64_then_flag60_and_completion_message68_candidate(u8 *j) {
    if (test_selected_player_BA0_mask20000_or_control_gate_candidate()) {
        j[4] = 3;
    } else {
        D_0048C019[0] = 3;
    }
    switch ((s8)j[4]) {
    case 0:
        j[4] = 1;
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 5);
        D_004778A4[D_0048BF7D[0] * 0x10E0] = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x64), 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x64), 1);
        break;
    case 2:
        EvFlag_PutAsOurs(*(s32 *)(j + 0x60), 1);
        request_mode0_spk_text_with_explicit_lifetime_priority_one(*(u16 *)(j + 0x68), 0x3C);
    case 3:
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 0);
        Job_Clear(j);
        break;
    }
}

s32 set_callback_cancel_phase_when_selected_player_control_gate_matches_candidate(u8 *j, u8 v, s32 mode);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 id);

void tick_message_with_optional_notification_and_completion_message68_candidate(u8 *j) {
    s32 id;

    set_callback_cancel_phase_when_selected_player_control_gate_matches_candidate(j, 3, 0);
    switch ((s8)j[4]) {
    case 0:
        id = *(s32 *)(j + 0x6C);
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 5);
        D_004778A4[D_0048BF7D[0] * 0x10E0] = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x70), 1);
        *(s8 *)(j + 4) += 1;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x70), 1);
        break;
    case 2:
        request_mode0_spk_text_with_explicit_lifetime_priority_one(*(u16 *)(j + 0x68), 0x3C);
    case 3:
        if (D_003AEF55[0] == *(s32 *)(j + 0x6C)) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 0);
        Job_Clear(j);
        break;
    }
}

void tick_selected_player_request8_message_and_flag64_completion_candidate(u8 *j) {
    DrawObjFull *p = &D_00476DD0[D_0048BF7D[0]];

    if (test_selected_player_BA0_mask20000_or_control_gate_candidate()) {
        j[4] = 4;
    } else {
        D_0048C019[0] = 3;
    }
    switch ((s8)j[4]) {
    case 0:
        *(s8 *)(j + 4) += 1;
        publish_actor_pending_interaction_code_candidate(p, 8);
        FIELD(p, u8, 0xAD4) = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        if (p->unkB98 == 6) {
            *(s32 *)(j + 0x70) += 1;
        }
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x70), 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 4);
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x70), 1);
        break;
    case 2:
        EvFlag_PutAsOurs(*(s32 *)(j + 0x64), 1);
        publish_actor_pending_interaction_code_candidate(p, 0);
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate((f32 *)((u8 *)p + 0x38), 0x66);
    case 4:
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 0);
        Job_Clear(j);
        break;
    }
}

extern u32 D_0048AD90[];

/* Is event flag n set? (The word is read into a local first: that is the original's operand order.) */

static inline u32 FlagTest(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

void tick_request_five_prompt_flag64_and_reset_actor_on_cleanup_candidate(u8 *j) {
    s32 id;

    set_callback_cancel_phase_when_selected_player_control_gate_matches_candidate(j, 3, 1);
    switch ((s8)j[4]) {
    case 0:
        id = *(s32 *)(j + 0x68);
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x70), 1);
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 5);
        D_004778A4[D_0048BF7D[0] * 0x10E0] = 2;
        *(s8 *)(j + 4) += 1;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x70), 1);
        break;
    case 2:
        EvFlag_PutAsOurs(*(s32 *)(j + 0x64), 1);
    case 3:
        if (D_003AEF55[0] == *(s32 *)(j + 0x68)) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        PlayerFlag_Put(*(s32 *)(j + 0x60), 0, j[0x100]);
        Job_Clear(j);
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 0);
        break;
    }
}

void tick_prompt_with_flag64_completion_overriding_cancel_and_owner_flag_outcome_candidate(u8 *j) {
    s32 id;

    set_callback_cancel_phase_when_selected_player_control_gate_matches_candidate(j, 3, 1);
    if (FlagTest(D_0048AD90, *(s32 *)(j + 0x64))) {
        j[4] = 2;
    }
    switch ((s8)j[4]) {
    case 0:
        id = *(s32 *)(j + 0x68);
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x70), 1);
        *(s8 *)(j + 4) += 1;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(*(s32 *)(j + 0x70), 1);
        break;
    case 2:
        EvFlag_PutAsOurs(*(s32 *)(j + 0x64), 1);
        if (D_003AEF55[0] == *(s32 *)(j + 0x68)) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        PlayerFlag_Put(*(s32 *)(j + 0x60), 0, j[0x100]);
        Job_Clear(j);
        break;
    case 3:
        if (D_003AEF55[0] == *(s32 *)(j + 0x68)) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        PlayerFlag_Put(*(s32 *)(j + 0x60), 1, j[0x100]);
        Job_Clear(j);
        break;
    }
}

void Char_SaveStart(DrawObjFull *o);
u16 Char_GetNetId(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 is_session_submode_1_or_2(void);
s32 test_registry_entity_owned_by_current_local_actor(s32 kind, u8 slot);
s32 Npc_GetLifeState(void *n);
void publish_zero_actor_transition_payload_candidate(u8 slot);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(void *o, u8 kind);

void start_substate_a1_and_publish_related_actor_request_candidate(DrawObjFull *o, DrawObjFull *p) {
    switch (p->type) {
    case 0:
        o->act[0] = 1;
        o->act[1] = 0xA1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->unkC64 = 2;
        o->unkC65 = 1;
        o->unkC66 = Char_GetNetId(p);
        serialize_actor_state_message_candidate(o, 8);
        p->unkC64 = 2;
        p->unkC65 = 1;
        p->unkC68[0] = 0;
        p->unkC66 = o->kind;
        o->unkC64 = 0;
        o->unkC65 = 0;
        o->unkC66 = Char_GetNetId(p);
        break;
    case 1:
        o->act[0] = 1;
        o->act[1] = 0xA1;
        o->act[2] = 2;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->unkC64 = 2;
        o->unkC65 = 1;
        o->unkC66 = Char_GetNetId(p);
        serialize_actor_state_message_candidate(o, 8);
        p->unkC64 = 2;
        p->unkC65 = 1;
        p->unkC68[0] = 0;
        p->unkC66 = o->kind;
        o->unkC64 = 0;
        o->unkC65 = 0;
        o->unkC66 = Char_GetNetId(p);
        break;
    }
}

void poll_actor_command_transition_and_route_primary_state_candidate(Npc *o) {
    s32 r;

    /* match: integer-address read of the step byte, so the later accesses don't share its address register */
    switch (*(s8 *)((s32)o + VER(0x1140, 0x1158))) {
    case 0:
        if (is_session_submode_1_or_2() == 1 && test_registry_entity_owned_by_current_local_actor(1, o->slot)) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 1);
        }
        FIELD(o, s8, VER(0x1140, 0x1158)) += 1;
        break;
    case 1:
        r = Npc_GetLifeState(o);
        if (r == 0) {
            FIELD(o, u8, VER(0x1140, 0x1158)) = 0;
            o->unkFCF = 2;
            if (!(o->unkBA0 & VER(0x80000, 0x8000000))) {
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
            FIELD(o, u8, VER(0x1140, 0x1158)) = 0;
            o->unkFCF = 4;
            publish_zero_actor_transition_payload_candidate(o->slot);
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 6);
        }
        break;
    }
}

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

void play_descriptor2dd_then_enter_state74_candidate(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2D;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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

void play_descriptor2e1_then_return_base_candidate(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2D;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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

extern u8 D_006DC3C0[];
extern u8 D_006DC220[];
extern f32 D_00239DDC;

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
            FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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

extern u8 D_006D5820[];
extern u8 D_006D5920[];

void play_single_descriptor10_transition_then_return_primary_one_state_cd(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= 0x800000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5820, 0.0f, 10.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_animation_track_flags_82(o);
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

void play_numeric_action2a_descriptor_then_enter_primary_one_state_ba_on_any_tick_result(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2A;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5920, 0.0f, 10.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[0] = 1;
            o->act[1] = 0xBA;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

extern u8 D_006DC128[];
void create_actor_bound_callback_task_candidate(DrawObjFull *o, u8 a, s32 b);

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
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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

extern u8 D_006DC328[];
extern u8 D_006DC138[];
void set_resource_instance_high_flag_from_signed_byte_switch_candidate(u8 a, s32 b);

void initialize_action3b_then_play_descriptor7101a8_and_park_in_phase_three(DrawObjFull *o) {
    o->unk54A |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->unk31[1] = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x3B;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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

void initialize_resource_flag_and_loop_descriptor64_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    o->unkBA0 |= 0x20000000;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        set_resource_instance_high_flag_from_signed_byte_switch_candidate(FIELD(o, u8, 0xC7C), 0);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC138, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
