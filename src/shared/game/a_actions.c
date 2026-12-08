/* GAME.BIN: character action states: the long-running states of a character (an action and its step in act[0..3]) and the
   record-event writers that pass a changed byte on to the other players. */

#include "common.h"
#include "ver.h"

#include "object.h"
extern u8 D_006D5938[];
extern u8 D_006D5940[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

extern u8 D_0071A000[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
extern u8 D_0071A005[];
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);

extern u8 D_006D5928[];
extern u8 D_006D5930[];
extern u8 D_006DC170[];

void flmatInit(f32 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void flvecApplyMat33(f32 *out, f32 *in, f32 *m);
void select_related_actor_motion_or_tick_when_already_selected_candidate(DrawObjFull *o, s32 motion, f32 start);
void finish_related_actor_reaction_by_health_candidate(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);

#include "effect.h"
#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern s8 D_003967D0[];
void update_effect_subrecords_candidate(Obj250L *p);
void release_render_work_child_matrix_records_candidate(Obj250L *p);
void func_00620530(Obj250L *p);
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 a);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *o);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);
void initialize_auxiliary_descriptor_route(void);
void initialize_compact_resource_record_route(void);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void *create_callback_task(void *owner, void *fn);
void func_005A8590(void);

extern s16 D_0023A7E8;
extern s16 D_0023A7EC;
extern u8 *D_003065F8[];
extern s8 D_003967F4[];
void memset(void *dst, int c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
void ItemSlot_RemoveObj(u8 i);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
void ItemSlot_Free(u8 i);
void request_bank2_sound_remapped(f32 *pos, s32 a);

extern u8 D_003967D6[];
extern u16 D_003065AA[];
extern u16 D_003065AC[];
extern u8 D_006D5FC8[];
typedef struct {
    u8 pad[0x24];
    s16 count;      /* 0x24 */
} SlotView;
void release_and_destroy_resource(s32 slot);
void integrate_slider_velocity(DrawObjFull *o);
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(DrawObjFull *o);
s32 count_active_type3200_instances(void);
s16 *ItemSlot_TypeInfo(void *slot);
void ItemSlot_SetItem(void *slot, s32 id);
void route_resource_operation_state_message_candidate(u8 slot, s32 player, s32 value);
void EvFlag_PutAsOurs(s32 id, s32 on);

extern u8 D_006D7190[];
extern s32 D_006D67C4[];
extern u32 D_00387F50[];
extern u8 D_0071A05A[];
extern DrawObjFull *D_00360100[];
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
u16 func_001ADEF0(s32 n);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void set_variant_f_action_state_and_initialize_counters_candidate(DrawObjFull *o, s32 act, s32 step);
void func_00346AD0(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, s32 fn, u8 player);

extern DrawObjFull D_00476DD0[];
extern s16 D_0023BB98;
extern u8 D_004700F0[];
extern u8 D_0038E774[];
extern u8 D_0039A3D0[];
extern u8 D_0070E4D0[];
extern u8 D_0070E4D1[];
extern u8 D_0070E4D2[];
void initialize_related_actor_transition_counter_or_random_variant_candidate(DrawObjFull *o);
void ItemSlot_UseUp(u8 slot);
void destroy_first_matching_inventory_content(DrawObjFull *o, s32 content);
s32 is_idle(void);
void release_model_parts_keep_motion(void *m);
void release_assets_by_key_range(s32 first, s32 n);
void flCompact(void);

void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
s32 initialize_record_route_work_phase_from_flags_candidate(void *rec, void *place);
void advance_record_route_work_phase_and_select_next_segment_candidate(void *rec, void *place);

extern u8 D_0071A075[];

extern void (*D_006D5300[])(DrawObjFull *o);
extern void (*D_006D52D0[])(DrawObjFull *o);
extern void (*D_006D6600[])(DrawObjFull *o);
extern void (*D_006D65A0[])(DrawObjFull *o);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 motion, f32 start);
void func_006050D0(DrawObjFull *o);
void spawn_linked_effects_72_73_74(DrawObjFull *o);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 a, s32 b);

void play_action2a_descriptor709268(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x2A;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5938, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, 0x54F) = 0;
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

void play_action2a_descriptor709270(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x2A;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5940, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, 0x54F) = 0;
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

/* Stores a value in byte 0x40 of a record and, in an online session, sends it to the other players as a type 0x39
   event. */
void write_record40_and_optionally_send_type39_event_candidate(u8 *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec[0x2B] == 1) {
            return;
        }
        D_0071A000[0] = 0x39;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec[0];
        D_0071A004[0] = value;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec[0x40] = value;
}

/* Stores a value in byte 0x39 of a record and, in an online session, sends it to the other players. */
void write_record39_and_optionally_send(u8 *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec[0x2B] == 1) {
            return;
        }
        D_0071A000[0] = 0x34;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec[0];
        D_0071A005[0] = value;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec[0x39] = value;
}

/* Stores a value in byte 0x2A of a record and, in an online session, sends it to the other players. */
void write_record2a_and_optionally_send(u8 *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec[0x2B] == 1) {
            return;
        }
        D_0071A000[0] = 0x32;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec[0];
        D_0071A005[0] = value;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec[0x2A] = value;
}

/* Starts the action 0x2A motion on the actor and ticks its animation. */
void initialize_action2a_motion(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x2A;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5928, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Starts the second action 0x2A motion on the actor and ticks its animation. */
void initialize_action2a_motion_transition(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x2A;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5930, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Starts the action 0x2D motion on the actor and ticks its animation. */
void initialize_visual_state2d(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x2D;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC170, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is
   pressed and its policy allows it. */
s32 allow_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if (o->unkCE2 & 0x80) {
        if (FIELD(o, u32, 0xF80) & 0xB3F) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Starts the related actor's motion 0xE, then finishes its reaction by its health when the animation ends. */
void related_actor_motion_e(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(o, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            finish_related_actor_reaction_by_health_candidate(o);
        }
        break;
    }
}

/* Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is
   pressed and its policy allows it. */
s32 allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if (o->unkCE2 & 0x80) {
        if (FIELD(o, u32, 0xF80) & 0xB3F) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o)) {
                return 1;
            }
        }
    }
    return 0;
}


/* Starts the related actor's motion 0xF, then finishes its reaction by its health when the animation ends. */
void related_actor_motion_f(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(o, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            finish_related_actor_reaction_by_health_candidate(o);
        }
        break;
    }
}

/* Updates an effect, waits out its delay, then fades it out and frees it. */
void tick_effect_fade_after_delay(Obj250L *p) {
    f32 fade;
    s16 delay;

    update_effect_subrecords_candidate(p);
    delay = p->unk12 - 1;
    p->unk12 = delay;
    if (delay < 0) {
        fade = FIELD(p, f32, 0x214) - FIELD(p, f32, 0xF0);
        FIELD(p, f32, 0x214) = fade;
        if (fade < 0.0f) {
            release_render_work_child_matrix_records_candidate(p);
            func_00620530(p);
        }
    }
}

/* Puts the actor in action 1, substate 0xD7 and starts its random counters. */
void enter_actor_action_one_d7(DrawObjFull *o) {
    o->unkCDD = 0x7F;
    set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 1);
    o->unkC = 0x3C;
    ENTER_ACTION_ONE(o, 0xD7);
    Char_SaveStart(o);
}

/* Returns 1 when the actor holds item 0x198 in an active slot; takes an inactive copy out of its inventory. */
s32 check_inventory_content_198_and_remove_inactive_first_match(DrawObjFull *o) {
    u8 slot = Char_FindItemSlot(o, 0x198);

    if (slot == 0) {
        return 0;
    }
    if (D_003967D0[slot * 60] == 0) {
        Char_TakeOutItem(o, slot);
        Char_TidyItems(o);
        return 0;
    }
    return 1;
}

/* Puts the actor in action 1, substate 0xBC once its metric has run out and a flag is set; returns 0. */
s32 enter_primary_one_state_bc(DrawObjFull *o) {
    if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
        if (FIELD(o, s8, 0x1F1) & 0x40) {
            ENTER_ACTION_ONE(o, 0xBC);
            Char_SaveStart(o);
        }
    }
    return 0;
}

/* Sets an animation track of the actor from its resource and records the chosen motion on that layer. */
void configure_animation_from_actor_resource518_then_store_selected_motion_halfword(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend) {
    configure_actor_animation_track_candidate(o, FIELD(o, void *, 0x518), motion, layer, start, blend);
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* For class 2 actors, starts a callback task when an animation event crosses the given frame. */
void create_class_two_actor_callback(s32 frame, DrawObjFull *o, f32 speed) {
    if (o->unkB98 == 2) {
        if (animation_event_crosses_frame_candidate_00543460(o, 1, (f32)frame, speed)) {
            create_callback_task(o, func_005A8590);
        }
    }
}

/* Puts the actor in substate 0xBC when a control bit is held, or in 0xBB when its metric has changed; returns 1
   for 0xBC and 0 otherwise. */
s32 interrupt_metric_state_to_bc(DrawObjFull *o) {
    u8 metric = o->unkCDD;

    if (FIELD(o, u32, 0xF78) & 0x10) {
        ENTER_ACTION_ONE(o, 0xBC);
        Char_SaveStart(o);
        return 1;
    }
    if (metric != reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o)) {
        ENTER_ACTION_ONE(o, 0xBB);
        Char_SaveStart(o);
    }
    return 0;
}

/* Sets up a follower's render fields (scale 1, visible), moves it to its next action and clears a 22-byte scratch
   area. */
void initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(DrawObjFull *o, void *scratch) {
    FIELD(o, u32, 0x200) = 0x2C083;
    FIELD(o, f32, 0xBC) = 1.0f;
    FIELD(o, f32, 0xB8) = 1.0f;
    FIELD(o, f32, 0xB4) = 1.0f;
    FIELD(o, f32, 0x210) = 1.0f;
    FIELD(o, f32, 0x20C) = 1.0f;
    FIELD(o, f32, 0x208) = 1.0f;
    FIELD(o, f32, 0x214) = 0.0f;
    o->unkC = 0;
    o->visible = 1;
    FIELD(o, f32, 0x224) = 1.0f;
    FIELD(o, f32, 0x220) = 1.0f;
    o->act[0]++;
    FIELD(o, u8 *, 0x1F0) = D_003065F8[0] + (o->unk30 << 6);
    memset(scratch, 0, 0x16);
}

/* When the actor is marked, takes its item object out of its slot and frees the slot if it is empty and freeable. */
void release_marked_instance(DrawObjFull *o) {
    u8 slot;

    if (FIELD(o, u32, 0x23C) & 0x40000000) {
        slot = FIELD(o, u8, 0x240);
        ItemSlot_RemoveObj(slot);
        if (*(s16 *)(D_003967F4 + slot * 60) <= 0) {
            if (ItemSlot_TestFlags(slot, 0x40000)) {
                ItemSlot_Free(slot);
            }
        }
    }
}

/* While motion 0x640 plays, plays sound 0x34 (0x103 in File 2) at the actor's position when the animation crosses
   frame 60. */
void scenario_one_motion640_position_audio34(DrawObjFull *o, f32 speed) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (FIELD(o, u16, 0x212)) {
    case 0x640:
        if (animation_event_crosses_frame_candidate_00543460(o, 1, 60.0f, speed)) {
            request_bank2_sound_remapped((f32 *)((u8 *)o + 0x38), VER(0x34, 0x103));
        }
        break;
    }
}

/* Tells whether four digit bytes of a task match the given four-digit code. */
s32 compare_four_task_digit_bytes_against_code(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}

/* Counts down the actor's wait, then moves it to its next substate with the sliding contact flag set; until then
   slides it. */
void enable_sliding_contact_flag(DrawObjFull *o) {
    /* match: the s16 temporary gives the original's sign re-extension of the decremented halfword. */
    s16 t = o->unkC - 1;

    o->unkC = t;
    if (t < 0) {
        o->act[1] = 3;
        o->act[2] = 0;
        FIELD(o, u8, 0x115) |= 1;
    } else {
        integrate_slider_velocity(o);
        apply_x_displacement_to_bound_pose_and_linked_entity_candidate(o);
    }
}

/* Counts down a pause, then starts the actor's return along positive x with a sound and a 480-frame timer. */
void begin_positive_x_return_after_pause(DrawObjFull *o) {
    /* match: the s16 temporary gives the original's sign re-extension of the decremented halfword. */
    s16 t = o->unkC - 1;

    o->unkC = t;
    if (t < 0) {
        o->act[1]++;
        FIELD(o, f32, 0xC0) = 5.75f;
        FIELD(o, f32, 0xCC) = 0.0f;
        FIELD(o, f32, 0xF0) = 5.75f;
        FIELD(o, f32, 0xD8) = 0.0f;
        o->unkC = 0x1E0;
        request_bank2_sound_remapped((f32 *)((u8 *)o + 0x38), 0x7A);
    }
}

/* Moves the actor along x and, when it reaches its limit, snaps it to its home position and ends the move. */
void advance_positive_x_return_and_snap(DrawObjFull *o) {
    integrate_slider_velocity(o);
    apply_x_displacement_to_bound_pose_and_linked_entity_candidate(o);
    if (!(o->unk38[0] < FIELD(o, f32, 0x508))) {
        o->act[0] = 3;
        o->act[1] = 0;
        *(Vec3 *)o->unk38 = *(Vec3 *)D_006D5FC8;
    }
}

/* Moves the quantity of one slot into another that has room; returns 1. */
s32 swap_pair_quantities(SlotView *a, SlotView *b) {
    s16 mine = b->count;

    if (mine < ItemSlot_TypeInfo(b)[4]) {
        if (a->count > 0) {
            b->count = a->count;
            a->count = mine;
        }
    }
    return 1;
}

/* Frees an item slot if it holds a type 0x3200 item and passes operation 4 on for it. */
void remove_type3200_and_route_operation_four_candidate(s32 slot) {
    u8 id = slot;

    release_and_destroy_resource(id);
    route_resource_operation_state_message_candidate(id, 0, 4);
}

/* Takes the object of an item slot out and frees the slot when it holds a type 0x3200 item. */
void release_and_destroy_resource(s32 slot) {
    if (*(u16 *)(D_003967D6 + (u16)slot * 60) == 0x3200) {
        ItemSlot_RemoveObj(slot);
        ItemSlot_Free(slot);
    }
}

/* Sets event flag 0x28 when the scenario is 0x23 and the room is 0x20. */
void set_flag28_only_for_scenario23(void) {
    if (D_003065AA[0] == 0x23) {
        if (D_003065AC[0] == 0x20) {
            EvFlag_PutAsOurs(0x28, 1);
        }
    }
}

/* Tells whether four digit bytes of a task match the given four-digit code. */
s32 compare_four_task_digit_bytes_code(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}

/* Clears a player flag for the record's owner and frees the job. */
void clear_flag60_for_record_owner(u8 *rec) {
    PlayerFlag_Put(*(s32 *)(rec + 0x60), 0, rec[0x100]);
    Job_Clear(rec);
}

/* Sets a player flag for the record's owner and frees the job. */
void set_flag60_for_record_owner(u8 *rec) {
    PlayerFlag_Put(*(s32 *)(rec + 0x60), 1, rec[0x100]);
    Job_Clear(rec);
}

/* In action 1, substate 2, sets the actor's phase byte to a random 0 or 1. */
void randomize_actor_6d_phase_b_for_state_one_two_candidate_0059F1A0(DrawObjFull *o) {
    if (o->act[0] == 1) {
        /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
        switch (o->act[1]) {
        case 2:
            o->act[3] = (u16)func_001ADEF0(1) & 1;
            break;
        }
    }
}

/* Ticks the actor's animation; returns whether it ended, or for motion 3 whether the actor's wait ran out. */
s32 tick_animation_and_report_timer_expiry(DrawObjFull *o) {
    s16 n;

    if (FIELD(o, u16, 0x1F2) == 3) {
        tick_actor_animation_tracks_candidate(o, 1.0f);
        n = o->unkE - 1;
        o->unkE = n;
        return n <= 0;
    }
    return (u8)tick_actor_animation_tracks_candidate(o, 1.0f);
}

/* Hides the actor and sets its flags and opacity for the hidden state. */
void hide_variant_e_actor(DrawObjFull *o) {
    o->visible = 0;
    o->unk54A = 0x1F;
    o->unk31[1] = 0xFF;
    FIELD(o, u8, 0xBA5) = 1;
    FIELD(o, u32, 0xC94) |= 0x209;
    FIELD(o, u8, 0xC2B) = 3;
    D_0071A05A[o->unkB98 * 96] = 3;
}

/* While the actor is in an early substate, looks for the nearest pickup and, when one is found, sends the actor to
   fetch it. */
void enter_variant_f_resource_seek(DrawObjFull *o) {
    u8 found;

    if (o->act[1] < 7) {
        found = ItemObj_FindNearestPickup(o->unk38, (f32 *)((u8 *)o + 0xC44));
        if (found != 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 1, 7);
            o->act[3] = found;
        }
    }
}

/* Runs the transition routine on each of the eight actor records that are active. */
void apply_376cf0_to_eight_active_transition_actor_records_candidate(void) {
    s32 i;
    DrawObjFull *p;

    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p = (DrawObjFull *)((u8 *)p + VER(0x10E0, 0x1100))) {
            if (p->active != 0) {
                func_00346AD0(p);
            }
        }
    }
}

/* For a collision proxy of a locally controlled class 0 actor, queues the actor's callback record and stores the
   proxy's value. */
void collision_proxy_request_class_zero_actor(DrawObjFull *proxy) {
    DrawObjFull *a = (DrawObjFull *)proxy->model;

    if (a->type == 0) {
        if (is_locally_controlled_actor(a)) {
            install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(8, 9, D_006D67C4[0], a->kind);
            D_00387F50[0] = FIELD(proxy, u8, 0x40);
        }
    }
}

/* Saves the related actor's action and moves it to action 2 or to action 1, substate 0, as its wait says. */
void reset_related_actor_action(DrawObjFull *o) {
    FIELD(o, u8, 0xBE8) = o->act[0];
    FIELD(o, u8, 0xBE9) = o->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    if (o->unkC != 0) {
        o->act[0] = 2;
        o->act[1] = 3;
    } else {
        o->act[0] = 1;
        FIELD(o, u8, 0xBA0) = 0;
        o->act[1] = 0;
        initialize_related_actor_transition_counter_or_random_variant_candidate(o);
    }
    FIELD(o, u8, 0xC36) = 1;
}

/* Takes a quantity from the second slot into the first when the first has room; returns 1 if it did. */
s32 swap_positive_resource_quantity(SlotView *a, SlotView *b) {
    s32 swapped = 0;
    s16 mine = a->count;

    if (mine < ItemSlot_TypeInfo(a)[4]) {
        if (b->count > 0) {
            a->count = b->count;
            swapped = 1;
            b->count = mine;
        }
    }
    return swapped;
}

/* Destroys the first item 0x34C2 in the record owner's inventory and frees the job. */
void consume_inventory_content34C2(u8 *rec) {
    destroy_first_matching_inventory_content(&D_00476DD0[rec[0x100]], 0x34C2);
    Job_Clear(rec);
}

/* In the special mode, releases three scene models and their assets and resets three ids to 0xFF. */
void release_special_mode_scene_models_and_reset_three_ids_candidate(void) {
    if (D_0023BB98 == 1) {
        release_model_parts_keep_motion(D_004700F0);
        release_model_parts_keep_motion(D_0038E774);
        release_model_parts_keep_motion(D_0039A3D0);
        release_assets_by_key_range(0x1800, 0x800);
        flCompact();
        D_0070E4D2[0] = 0xFF;
        D_0070E4D1[0] = 0xFF;
        D_0070E4D0[0] = 0xFF;
    }
}

/* Counts down a vibration timer and puts the actor in action 1, substate 0xD8 when its metric changes; returns 0. */
s32 tick_actor_cdd_metric_and_enter_d8(DrawObjFull *o) {
    u8 metric = o->unkCDD;

    if (o->unkC != 0) {
        o->unkC--;
    } else {
        request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
        o->unkC = 0x3C;
    }
    if (metric != reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o)) {
        ENTER_ACTION_ONE(o, 0xD8);
        Char_SaveStart(o);
    }
    return 0;
}

/* Counts down a vibration timer and, once the metric has run out and a flag is set, clears a player flag and puts
   the actor in substate 0xD9; returns 0. */
s32 tick_actor_cdd_metric_and_enter_d9(DrawObjFull *o) {
    if (o->unkC != 0) {
        o->unkC--;
    } else {
        request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
        o->unkC = 0x3C;
    }
    if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
        if (FIELD(o, s8, 0x1F1) & 0x40) {
            PlayerFlag_Put(0xF, 0, o->kind);
            ENTER_ACTION_ONE(o, 0xD9);
            Char_SaveStart(o);
        }
    }
    return 0;
}

/* Puts the actor in action 2, substate 1 when its resource and a control bit allow it (returns 1), else applies
   the control policy and returns 0. */
s32 enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if (FIELD(o, u16, VER(0xCA8, 0xCB8)) != 0 && (FIELD(o, u32, VER(0xF80, 0xF90)) & 3)) {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o);
    return 0;
}

/* Runs the callback for the actor's class: one table when the game is idle and the actor is flagged, another
   otherwise. */
void dispatch_work_class_callback_through(DrawObjFull *o) {
    if (is_idle() == 1 && FIELD(o, u8, 0x100) != 0) {
        D_006D5300[o->type](o);
    } else {
        D_006D52D0[o->type](o);
    }
}

#ifdef VERSION_F2
extern void (*D_0074DEA0[])(DrawObjFull *o);
extern void (*D_0074DE40[])(DrawObjFull *o);
#endif
/* Runs the callback for the actor's class: one table when the game is idle and the actor is flagged, another
   otherwise. */
void dispatch_guest_callback_category(DrawObjFull *o) {
    if (is_idle() == 1 && FIELD(o, u8, 0x100) != 0) {
#ifdef VERSION_F2
        D_0074DEA0[o->type](o);
#else
        D_006D6600[o->type](o);
#endif
    } else {
#ifdef VERSION_F2
        D_0074DE40[o->type](o);
#else
        D_006D65A0[o->type](o);
#endif
    }
}

/* Starts motion 0xA with linked effects and a sound, then sends the actor to action 4 when the animation ends. */
void variant_f_motion_terminal_effect(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 0xA, 0.0f);
        func_006050D0(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->unk544 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 4, 3);
        }
        break;
    }
}

/* Starts motion 0xB with linked effects and a sound, then sends the actor to action 4 when the animation ends. */
void variant_f_motion_b_terminal_effect(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 0xB, 0.0f);
        func_006050D0(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->unk544 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 4, 3);
        }
        break;
    }
}

/* The same sequence as play_action2a_descriptor709268 with motion 0x25 and another descriptor. */
extern u8 D_006D54C0[];

void actor_motion02fe_phase_sequence(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x25;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D54C0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, 0x54F) = 0;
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
