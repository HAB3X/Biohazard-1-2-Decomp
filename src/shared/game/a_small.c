/* GAME.BIN: small first-half functions that only set a few bytes or pass their arguments on to another function. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"

extern u8 D_003939E0[];
extern u8 D_0035FF60[];
extern DrawObjFull *D_0023BE04;
extern Obj250L *D_0023BDD8[2];
extern void *D_0023BD48;
extern void *D_0023BD4C;
extern u8 D_00719F80[];
extern u8 D_0048AEA8[];
extern u8 D_0048C01D[];
extern u8 D_0048C00E[];
extern u8 D_0048C00C[];
extern u8 D_0048C00D[];

void request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(s32 a, s32 b, s32 c, s32 d, s32 e);
void admit_actor_scene_slot_and_choose_interaction_matrix_program_candidate(void *o, u8 model);
void finish_actor_interaction_and_clear_room_flags_candidate(void *o);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
void func_00551F20(void *p);
void Char_SaveStart(DrawObjFull *o);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
s32 sample_joint_effect_children_and_advance_two_step_render_counters(DrawObjFull *o);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void release_first_matching_asset_for_each_key_in_range_candidate(s32 first, s32 n);
void flCompact(void);
void func_006AB4E0(s32 a);
void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(DrawObjFull *o);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(void *t, s16 motion, f32 start, f32 blend);
void initialize_each_bank_track_and_store_motion_selector_candidate(void *o, s32 sel, s32 motion);
void lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(void *o, s32 m, s32 x);
void Job_Clear(void *j);
void func_00596850(void *o);
void func_005A7D80(void);
void set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(void *h, s32 category, s32 phase);
void save_actor_5fa_state_then_select_primary_one_secondary_from_previous_zero_candidate(void *o);
void sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(void *pos, s32 a, s32 b, s32 c, s32 d);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(void *o);

extern u8 *D_003065F4[];
extern DrawObjFull *D_0023BDDC;
extern void (*D_006D5680[])(DrawObjFull *o);
typedef struct {
    void (*fn[5])(DrawObjFull *o);
} StateTable;
extern StateTable D_006D57B0;
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void allocate_eight_moving_work_variants_only_in_scenario1_room17(void);
void spawn_seven_parentless_follow_work_variants_in_scenario1_room14(void);
void func_005489B0(DrawObjFull *o);
void mark_joint_effect_for_thirty_count_fade_when_owner_status_or_identity_is_invalid(DrawObjFull *o);
void follow_linked_actor_d7_d8_d9_sequence_and_publish_completion(DrawObjFull *o);
void advance_fallback_sequence_and_enable_selected_parts_after_signed_timer(DrawObjFull *o);

extern DrawObjFull *D_0023BE58;
extern void (*D_0023A808[1])(DrawObjFull *o);
extern void (*D_0023A80C[1])(DrawObjFull *o);
extern u32 D_0048AD90[];
void remap_special_resource_content_and_detach_matching_current_item_candidate(DrawObjFull *o, s32 a, s32 b);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);

extern u8 D_0048AC10[];
extern u8 D_003AEF52[];
extern u8 D_003AEF75[];
extern u8 D_003AEF77[];
extern s16 D_003AEF56[];
extern s16 D_003AEF7C[];
extern s16 D_003AEF7E[];
extern f32 D_003AEF80[];
extern u8 D_004700F0[];
extern u8 D_0038E774[];
void set_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);
void clear_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);
s32 Thing_PickTarget(DrawObjFull *t, s32 range);
u8 choose_nearest_resource_action_or_cached_same_room_related_actor(DrawObjFull *o);
u8 find_unowned_flagged_resource_id_by_group_and_content_candidate(void *a, s32 content);
void remove_type3200_and_route_operation_four_candidate(s32 id);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(DrawObjFull *t);
s32 is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *t, s8 n);
void *create_child_render_work_and_optional_parent_matrix_candidate(void *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void update_effect_with_random_yaw(Obj250L *p);
void release_model_parts_auxiliary_and_part_array_keep_motion_candidate(void *m);

extern u8 D_0048BF89[];
extern u8 D_0048BF8B[];
extern u8 *D_0023BEC0;
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void route_session_operation_to_overlay_entry_810AC0_or_812B80(void);
void set_scenario_primary_and_clear_three_subphases_and_timer_candidate(s8 state);
void flSetRenderState(int state, u32 value);
void clear_actor_transient_command_and_restore_saved_word_candidate(DrawObjFull *o);

extern void (*D_006D6250[])(DrawObjFull *o);
extern void (*D_006D7FB0[])(DrawObjFull *o);
extern void (*D_006D8B80[])(DrawObjFull *o);
extern void (*D_006DAE50[])(DrawObjFull *o);
extern s8 D_006E7878[];
extern s8 D_006E7880[];
extern s8 D_006E78A8[];
void func_00604750(DrawObjFull *o, f32 c, s32 a, f32 d, s32 b);

extern s8 D_006E7840[];
extern s8 D_006E78C8[];
extern s8 D_006E7870[];
extern s8 D_006E7868[];
extern u8 D_0030659C[];
void Char_RunAction(DrawObjFull *o);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);

extern s8 D_006E78D8[];
extern s8 D_006E78B8[];
extern s8 D_006E78B0[];
extern s8 D_006E78A0[];

extern u8 D_0048C007[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void request_room_owner_by_session_mode_candidate(s32 id);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void request_class_zero_actor_sound_from_identity_bank_candidate(DrawObjFull *o, s32 a);

s32 choose_actor_5fa_directional_reaction_motion_from_attacker_yaw_and_height_candidate(DrawObjFull *o);
void request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(DrawObjFull *o, s32 motion);
void activate_actor_animation_track_banks(DrawObjFull *o);
void save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(DrawObjFull *o, s32 primary, s32 secondary);

void request_mode2_spk_text_with_sixty_lifetime_and_priority_one(s32 text) {
    request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(text, 2, 0, 0x3C, 1);
}

void request_mode2_spk_text_with_explicit_lifetime_priority_and_zero_delay(s32 text, s32 life, s32 prio) {
    request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(text, 2, 0, life, prio);
}

void clear_room_flag_slot_three_and_notify(u8 row, u8 bit) {
    FlagWord_ClearTold(row, bit, 3);
}

void finish_actor_interaction_adapter_candidate(void *o) {
    finish_actor_interaction_and_clear_room_flags_candidate(o);
}

void publish_actor_pending_interaction_code_candidate(void *o, u8 code) {
    FIELD(o, u8, 0xAD4) = 1;
    FIELD(o, u8, 0xAD5) = code;
}

void clear_pose_work_active_and_render_flags_then_return_pool_record(u8 *w) {
    w[0] = 0;
    w[1] = 0;
    func_00551F20(w);
}

void select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(void *t, s32 motion) {
    configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, 0.0f, 0.0f);
}

void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(void *o, s32 motion) {
    initialize_each_bank_track_and_store_motion_selector_candidate(o, FIELD(o, s32, 0x51C), motion);
}

#ifdef VERSION_F2
void func_0055F9D0(void *o, s32 m, s32 x);
#endif
void lookup_actor_motion_variant_through_current_descriptor_adapter_candidate(void *o, s32 m) {
#ifdef VERSION_F2
    func_0055F9D0(o, FIELD(o, s32, 0x51C), m);
#else
    lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(o, FIELD(o, s32, 0x51C), m);
#endif
}

void clear_callback_record_category_twenty_tail_adapter_candidate(void *j) {
    Job_Clear(j);
}

void clear_callback_record_registered_tail_adapter_candidate(void *j) {
    Job_Clear(j);
}

void request_matching_category_three_callback_phase_seven_candidate(void *h) {
    set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(h, 3, 7);
}

void request_matching_category_four_callback_phase_five_candidate(void *h) {
    set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(h, 4, 5);
}

void clear_camera_curve_channel_state_108_bytes_candidate(void) {
    memset(D_0035FF60, 0, 0x6C);
}

void secondary_three_response_alias_to_directional_ballistic_handler_candidate(void *o) {
    func_00596850(o);
}

void secondary_three_second_response_alias_to_directional_ballistic_handler_candidate(void *o) {
    func_00596850(o);
}

void func_005A7D70(void) {
    func_005A7D80();
}

void tail_select_actor_5fa_primary_one_from_saved_secondary_candidate(void *o) {
    save_actor_5fa_state_then_select_primary_one_secondary_from_previous_zero_candidate(o);
}

void sample_first_route_point_with_unrestricted_following_node_candidate(void *pos, s32 a, s32 c) {
    sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, a, -1, c, 0);
}

void tail_actor_60f710_primary_three_secondary_nine_to_secondary_three_transition(void *o) {
    set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(o);
}

void request_mode0_spk_text_with_explicit_delay_lifetime_and_priority(s32 text, s32 delay, s32 life, s32 prio) {
    request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(text, 0, delay, life, prio);
}

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

void enter_actor_action_one_d9_and_save_transform(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD9);
    Char_SaveStart(o);
}

void enter_actor_action_one_db_and_save_transform(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDB);
    Char_SaveStart(o);
}

void advance_joint_effect_samples_and_enter_release_phase_on_nonzero_completion(DrawObjFull *o) {
    if (sample_joint_effect_children_and_advance_two_step_render_counters(o)) {
        o->act[0] = 3;
    }
}

void set_seven_sequence_part_visibility_bytes_from_mask_38(u8 *o) {
    s32 i;

    for (i = 0; i < 7; i++) {
        o[0xF4 + i] = ((1 << i) & 0x38) != 0;
    }
}

void set_cdd_metric_sixty_then_enter_primary_one_state_b9(DrawObjFull *o) {
    FIELD(o, u8, 0xCDD) = 0x3C;
    ENTER_ACTION_ONE(o, 0xB9);
    Char_SaveStart(o);
}

void apply_three_signed_angles_to_selected_model_node_matrix40(DrawObjFull *o, u8 node, s16 *ang) {
    u8 *m = FIELD(o, u8 *, 0x34);

    func_00340310(ang[0], ang[1], ang[2], (f32 *)(((u8 **)(m + 0x820))[node] + 0x40));
}

void initialize_actor_pose_request_task_and_action5_candidate(u8 *w, DrawObjFull *o) {
    w[4] = 1;
    w[5] = 0;
    w[6] = 0;
    w[3] = 3;
    publish_actor_pending_interaction_code_candidate(o, 5);
}

void enter_actor_family_saved_transform_interpolation_state(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 8);
}

void func_005903E0(s8 *p) {
    if (p[1] == 0) {
        D_0023BD48 = p;
    } else {
        D_0023BD4C = p;
    }
}

void enter_actor_primary_one_secondary_fifteen_and_clear_subphases(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xF);
}

void enter_actor_primary_seven_cached_pose_interpolation_with_cleared_subphases_candidate(DrawObjFull *o) {
    o->act[0] = 7;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
}

Obj250L *func_005AFC90(s32 kind) {
    Obj250L *p;

    for (p = D_0023BDD8[0]; p != NULL; p = p->next) {
        if (p->kind == kind) {
            break;
        }
    }
    return p;
}

void enter_variant_e_saved_state_interpolation_without_initializer_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD);
}

void enter_variant_f_saved_transform_interpolation_without_initializer_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 9);
}

void func_005CEBC0(void) {
    release_first_matching_asset_for_each_key_in_range_candidate(0x4000, 1);
    flCompact();
}

void func_005D2240(void) {
    release_first_matching_asset_for_each_key_in_range_candidate(0x2600, 1);
    flCompact();
}

void set_control_gate_4bae8d(void) {
    D_0048C01D[0] = 1;
}

void clear_control_gates_and_tail_cleanup_candidate(void) {
    D_0048C01D[0] = 0;
    D_0048C00E[0] = 0;
    D_0048C00C[0] = 0;
    D_0048C00D[0] = 0;
    func_006AB4E0(0);
}

void set_actor_primary_one_secondary_fifteen_and_reset_subphases(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xF);
}

void set_actor_60bd20_primary_one_received_interpolation_secondary_eight(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 8);
}

void enter_actor_61c3e0_primary_one_snapshot_interpolation_state_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x15);
}

void set_actor_action_one_secondary_6c_and_tail_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6C);
    Char_SaveStart(o);
}

void set_actor_action_one_secondary_70_and_tail_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x70);
    Char_SaveStart(o);
}

void set_actor_action_one_secondary_80_and_tail_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x80);
    Char_SaveStart(o);
}

void set_actor_primary_one_secondary13_and_clear_nested_phases(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x13);
}

DrawObjFull *func_00634C00(s32 id) {
    DrawObjFull *p;

    for (p = D_0023BE04; p != NULL; p = p->next) {
        if (p->unkBB4 == id) {
            break;
        }
    }
    return p;
}

void service_scripted_motion_callback_only_for_secondary23(DrawObjFull *o) {
    if (o->act[1] == 0x23) {
        initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(o);
    }
}

void func_00557380(DrawObjFull *o) {
    o->visible = 0;
}

void func_0055EF10(DrawObjFull *o) {
    o->visible = 0;
}

void deactivate_linked_collision_proxy_return_adapter(void *o) {
    FIELD(o, u8, 0x3C) = 0;
}

void retain_actor_61c3e0_primary_five_hidden_disabled_motion_state_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
#ifdef VERSION_F2
    FIELD(o, u8, 0xBBD) = 1;
    FIELD(o, u8, 0xC9E) = 1;
#else
    FIELD(o, u8, 0xBA5) = 1;
    o->unkC82 = 1;
#endif
    o->visible = 0;
}

void queue_actor_command_secondary_selector_byte_candidate(void *o, u8 sel) {
    FIELD(o, u8, 0x114C) = 1;
    FIELD(o, u8, 0x114D) = sel;
}

void set_actor_command_pending_flag_and_global_notification_byte(DrawObjFull *o) {
    o->unkBD0 = 1;
    D_0048AEA8[0] = 1;
}

void set_actor_ba0_transient_command_bit200000(DrawObjFull *o) {
    o->unkBA0 |= 0x200000;
}

void set_actor_ba0_command_bit200000_and_pending_byte(DrawObjFull *o) {
    o->unkBA0 |= 0x200000;
    o->unkBD0 = 1;
}

void store_shared_control_byte_by_low8_index_candidate(u8 index, u8 value) {
    D_00719F80[index] = value;
}

void set_actor_flag400_and_reset_motion_candidate(DrawObjFull *o) {
    o->unkBA0 |= VER(0x400, 0x10);
    Char_DropHeldItems(o, 0);
}

void publish_actor_category_model_variant_and_pose_dirty_bytes(DrawObjFull *o, u8 model, u8 variant) {
    o->unkB98 = model;
    o->unk54D = variant;
    FIELD(o, u8, VER(0xBBC, 0xBD0)) = 0;
    o->unk553 = 1;
}

u32 get_actor_d90_unsigned_halfword(DrawObjFull *o) {
    return o->unkD90;
}

s32 get_actor_primary_or_fallback_related_identity_byte(DrawObjFull *o) {
    if (FIELD(o, u8, 0x14A) != 0xFF) {
        return FIELD(o, u8, 0x14B);
    }
    return FIELD(o, u8, 0x149);
}

void clear_actor_ba0_bit_80000(DrawObjFull *o) {
    o->unkBA0 &= ~0x80000;
}

void clear_nonnull_class_zero_actor_d28_word(DrawObjFull *o) {
    if (o != NULL && o->type == 0) {
        o->unkD28 = 0;
    }
}

void clear_actor_flag_200000_candidate(DrawObjFull *o) {
    o->unkBA0 &= ~0x200000;
}

f32 select_scripted_animation_tick_factor_one_or_half_from_b40(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 0.5f;
}

f32 select_scripted_blend_duration_factor_one_or_two_from_b40(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 2.0f;
}

void func_005479C0(s32 mode) {
    switch (mode) {
    case 0:
        allocate_eight_moving_work_variants_only_in_scenario1_room17();
        break;
    case 1:
        spawn_seven_parentless_follow_work_variants_in_scenario1_room14();
        break;
    }
}

void func_00547A10(void) {
    DrawObjFull *p;

    for (p = D_0023BDDC; p != NULL; p = p->next) {
        if (FIELD(p, s32, 0x200) & 0x20000) {
            p->act[0] = 2;
        }
    }
}

void func_00548970(DrawObjFull *o) {
    /* match: the s16 temporary gives the original's sign re-extension of the decremented halfword. */
    s16 n = o->unkC - 1;

    o->unkC = n;
    if (n < 0) {
        o->act[0] = 2;
        o->visible = 1;
        func_005489B0(o);
    }
}

void enter_actor_action_one_da_save_and_serialize_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDA);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void enter_actor_action_one_dc_save_and_serialize_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDC);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void enter_actor_action_one_df_save_and_serialize_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDF);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

s32 resolve_resource_byte_id_table16_00551650(u8 id) {
    if (id >= 16) {
        return 0;
    }
    return (*(u8 **)(D_003065F4[0] + 0x8000))[id];
}

void enable_pose_work_render_flag_on_initial_update_only(DrawObjFull *o) {
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        break;
    case 1:
        break;
    }
}

void func_00554810(DrawObjFull *o) {
    mark_joint_effect_for_thirty_count_fade_when_owner_status_or_identity_is_invalid(o);
    D_006D5680[o->act[0]](o);
}

s32 actor_category_zero_transition_predicate_candidate_00555BF0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 actor_category_zero_transition_predicate_candidate_00555D50(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

void dispatch_five_linked_actor_visibility_sequence_states(DrawObjFull *o) {
    StateTable states = D_006D57B0;

    states.fn[o->act[0]](o);
}

void dispatch_linked_sequence_or_timed_fallback_by_secondary_byte(DrawObjFull *o) {
    if (o->act[1] == 0) {
        follow_linked_actor_d7_d8_d9_sequence_and_publish_completion(o);
    } else {
        advance_fallback_sequence_and_enable_selected_parts_after_signed_timer(o);
    }
}

void enter_primary_one_secondary_cf_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCF);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void enter_primary_one_secondary_ce_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCE);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void enter_primary_one_secondary_be_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xBE);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void enter_primary_one_secondary_c2_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xC2);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void enter_primary_one_secondary_c3_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xC3);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

s32 enter_primary_one_state_cd_when_f7c_bit8_is_set(DrawObjFull *o) {
    if (FIELD(o, u32, 0xF7C) & 8) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 enter_primary_one_state_cd_when_f7c_bit4_is_set(DrawObjFull *o) {
    if (FIELD(o, u32, 0xF7C) & 4) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

void func_0055EC70(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_0023A808[o->act[1]](o);
    }
}

void func_0055EF20(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_0023A80C[o->act[1]](o);
    }
}

s32 actor_action_three_state64_resource_adapter(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        remap_special_resource_content_and_detach_matching_current_item_candidate(o, 0, FIELD(o, u8, VER(0xC7C, 0xC8C)));
        break;
    }
    return 0;
}

void spawn_node41_effect_on_bank_one_animation_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, (f32)frame, speed)) {
        spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
    }
}

void motion3_35_node14_effect_profile1_at_frame1a_candidate(DrawObjFull *o) {
    switch (FIELD(o, u16, 0x212)) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1);
        break;
    }
}

void motion12_44_node14_effect_profile1_at_frame12_candidate(DrawObjFull *o) {
    switch (FIELD(o, u16, 0x212)) {
    case 0x12:
    case 0x44:
        MotEvent_Effect(0x12, o, 0, 0x14, 1);
        break;
    }
}

void alternate_motion3_35_node14_effect_profile1_at_frame1a_candidate(DrawObjFull *o) {
    switch (FIELD(o, u16, 0x212)) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1);
        break;
    }
}

void finish_sliding_cycle_reset_action_and_optional_scenario_flag_candidate(DrawObjFull *o) {
    if (D_0048AD90[3] & 1) {
        EvFlag_PutAsOurs(0x60, 0);
    }
    o->act[0] = 1;
    request_scenario_remapped_bank_two_sound_with_optional_position_candidate((f32 *)((u8 *)o + 0x38), 0x7B);
}

void set_actor_d90_target_xyz_and_clear_delta_fields_candidate(DrawObjFull *o, f32 *pos, s32 frames) {
    s32 n = 1;

    if (frames != 0) {
        n = (u16)frames;
    }
    o->unkD90 = n;
    *(Vec3 *)o->unkD74 = *(Vec3 *)pos;
    o->unkD80[0] = 0.0f;
    o->unkD80[1] = 0.0f;
    o->unkD80[2] = 0.0f;
    o->unkD8E = 0;
}

void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(s16 a, u8 b, s16 c, f32 d) {
    D_003AEF77[0] = b;
    D_003AEF7E[0] = c;
    D_003AEF75[0] = 5;
    D_003AEF7C[0] = a;
    D_003AEF80[0] = d;
    D_003AEF52[0] = 0;
}

void func_005903A0(void) {
    s32 i;

    D_0023BD48 = NULL;
    D_0023BD4C = NULL;
    D_003AEF56[0] = 0;
    for (i = 3; i >= 0; i--) {
        D_0048AC10[0x290 + i] = 0;
    }
}

void collision_proxy_set_auxiliary_work_bit_for_class_zero_selector_zero_candidate(DrawObjFull *o) {
    if (FIELD(o->model, u8, 2) == 0) {
        switch (FIELD(o, s32, 0x40)) {
        case 0:
            set_scene_auxiliary_work_bit_by_signed_index_candidate(FIELD(o, s32, 0x48));
            break;
        case 1:
            break;
        }
    }
}

void collision_proxy_set_or_clear_auxiliary_bit_and_optionally_deactivate_candidate(DrawObjFull *o) {
    if (FIELD(o, s32, 0x44) != 0) {
        set_scene_auxiliary_work_bit_by_signed_index_candidate(FIELD(o, s32, 0x48));
    } else {
        clear_scene_auxiliary_work_bit_by_signed_index_candidate(FIELD(o, s32, 0x48));
    }
    if (FIELD(o, s32, 0x4C) == 0) {
        FIELD(o, u8, 0x3C) = 0;
    }
}

u8 refresh_related_target_and_resource_choice_then_return_either_success_candidate(DrawObjFull *o) {
    u8 target = Thing_PickTarget(o, 0xFA);
    u8 resource = choose_nearest_resource_action_or_cached_same_room_related_actor(o);

    return target || resource;
}

s32 remove_first_room_unowned_resource_3200_if_nonzero_slot_candidate(void *room) {
    u8 id = find_unowned_flagged_resource_id_by_group_and_content_candidate(room, 0x3200);

    if (id != 0) {
        remove_type3200_and_route_operation_four_candidate(id);
        return 1;
    }
    return 0;
}

s32 force_category_nine_idle_state_when_room_authority_is_denied(DrawObjFull *o) {
    if (!(u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(o)) {
        ENTER_ACTION_ONE(o, 0);
        return 1;
    }
    return 0;
}

void forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_005A37B0(DrawObjFull *o) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, FIELD(o, s8, 0xC36));
    }
}

void or_packed_low_and_high_nibbles_into_two_primary_animation_channel_flags_candidate(DrawObjFull *o, s8 packed) {
    s8 lo = packed & 0xF;
    s8 hi = (packed & 0xF0) >> 4;

    FIELD(o, s8, 0x1F1) |= lo;
    FIELD(o, s8, 0x211) |= hi;
}

void func_005A7D30(DrawObjFull *o) {
    DrawObjFull *t = (DrawObjFull *)o->unk24;

    if (t != NULL) {
        if (t->act[0] != 2 || t->act[1] != 0xB) {
            o->act[0] = 3;
        }
    }
    func_005A7D80();
}

void spawn_effect62_at_position_with_flag80_candidate(f32 *pos) {
    u8 *e = create_child_render_work_and_optional_parent_matrix_candidate(NULL, pos, 0xC, 0x62, 0, 0x1A193,
                                                                       update_effect_with_random_yaw);

    if (e != NULL) {
        FIELD(e, s16, 0x23E) = 0x80;
    }
}

void func_005B45C0(DrawObjFull *o) {
    o->act[0] = 3;
    o->act[2] = 0;
    o->act[3] = 0;
    if (FIELD(o, u8, 0xBA5) != 0) {
        o->act[1] = 7;
    } else {
        o->act[1] = 6;
    }
}

void variant_f_hide_and_suppress_motion_terminal_action_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
#ifdef VERSION_F2
    FIELD(o, u8, 0xBBD) = 1;
    FIELD(o, u8, 0xC9E) = 1;
#else
    FIELD(o, u8, 0xBA5) = 1;
    o->unkC82 = 1;
#endif
    o->visible = 0;
    if (o->act[2] == 0) {
        o->act[2]++;
    }
}

void release_two_scene_models_and_resource_range_candidate(void) {
    release_model_parts_auxiliary_and_part_array_keep_motion_candidate(D_004700F0);
    release_model_parts_auxiliary_and_part_array_keep_motion_candidate(D_0038E774);
    release_first_matching_asset_for_each_key_in_range_candidate(0x1800, 0x800);
}

void set_actor_action_one_secondary_1d_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x1D);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void set_actor_action_one_secondary_1a_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x1A);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void set_actor_action_one_secondary_6b_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6B);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void set_actor_action_one_secondary_61_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x61);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void set_actor_action_one_secondary_0_snapshot_and_publish_selector_1_005F4C70(DrawObjFull *o) {
    o->unkBD0 = 1;
    ENTER_ACTION_ONE(o, 0);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

void set_actor_action_one_secondary_2e_variant_0_and_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 0;
    o->unkBD0 = 1;
}

void set_actor_action_one_secondary_2e_variant_1_and_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 1;
    o->unkBD0 = 1;
}

void set_actor_action_one_secondary_2e_variant_2_and_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 2;
    o->unkBD0 = 1;
}

void set_actor_action_one_secondary_2e_variant_3_and_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 3;
    o->unkBD0 = 1;
}

void set_actor_action_one_secondary_2e_variant_4_and_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 4;
    o->unkBD0 = 1;
}

s32 condition_test_selected_bit_in_scene_bank_four_b_nine_c_zero_zero_candidate(void *c) {
    s32 n = FIELD(c, u16, 2);
    u32 word = D_0048AD90[(u32)n >> 5];

    return (word & (1 << (n % 32))) != 0;
}

void select_actor_5fa_primary_three_terminal_reaction_six_or_seven_candidate(DrawObjFull *o) {
    o->act[0] = 3;
    o->act[2] = 0;
    o->act[3] = 0;
    switch (FIELD(o, u8, 0xBA3)) {
    case 1:
        o->act[1] = 6;
        break;
    case 0:
        o->act[1] = 7;
        break;
    }
}

void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005CC6A0(DrawObjFull *o, s32 motion) {
    if (FIELD(o, s16, 0x520) != motion) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, motion, 0.0f, 0.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

void request_scenario_exit_primary_c_when_control_byte_f9_set_candidate(void) {
    if ((s8)D_0048BF89[0] != 0) {
        D_0048BF8B[0] = 1;
        route_session_operation_to_overlay_entry_810AC0_or_812B80();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
    }
}

void write_gs_register67_alpha_when_actor_selector_matches_candidate(DrawObjFull *o, s32 selector) {
    s8 sel = FIELD(o, s8, VER(0xCA0, 0xCBA));

    if (sel != -1 && sel == selector) {
        flSetRenderState(0x67, (FIELD(o, u8, VER(0xCA1, 0xCBB)) << 24) | 0xFFFFFF);
    }
}

void clear_actor_transient_command_then_set_secondary6f_and_snapshot_candidate(DrawObjFull *o) {
    clear_actor_transient_command_and_restore_saved_word_candidate(o);
    ENTER_ACTION_ONE(o, 0x6F);
    Char_SaveStart(o);
}

void conditionally_set_actor_secondary_e0_from_type2b_and_state6d_candidate(DrawObjFull *o) {
    if (FIELD(o, u8, VER(0x54F, 0x54B)) == 0x2B && o->act[1] == 0x6D) {
        ENTER_ACTION_ONE(o, 0xE0);
        Char_SaveStart(o);
    }
}

s32 actor_category_zero_transition_predicate_candidate_005F7CA0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 actor_category_zero_transition_predicate_candidate_005F7CE0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 actor_category_zero_transition_predicate_candidate_005F7D20(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 actor_category_zero_transition_predicate_candidate_005F7E80(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 actor_category_zero_transition_predicate_candidate_005F7EC0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 actor_category_zero_transition_predicate_candidate_005F81F0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 actor_category_zero_transition_predicate_candidate_005F8230(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 actor_category_zero_transition_predicate_candidate_005F82E0(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

s32 actor_action_one_primary_state39_control_transition_adapter(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

void set_actor_action_one_secondary_39_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x39);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void set_actor_action_one_secondary_7f_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x7F);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

void set_actor_action_one_secondary_b6_snapshot_and_publish_selector_1(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB6);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

void set_actor_action_one_secondary_b8_snapshot_and_publish_selector_1(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB8);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

s32 select_actor_secondary81_from_f7c_bit8_candidate(DrawObjFull *o) {
    if (FIELD(o, u32, 0xF7C) & 8) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 select_actor_secondary81_from_f7c_bit4_candidate(DrawObjFull *o) {
    if (FIELD(o, u32, 0xF7C) & 4) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 resume_substate09_phase_one_from_f80_bit2(DrawObjFull *o) {
    if (FIELD(o, u32, VER(0xF80, 0xF90)) & 2) {
        o->act[0] = 1;
        o->act[1] = 0x9;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 resume_substate0c_phase_one_from_f80_bit1(DrawObjFull *o) {
    if (FIELD(o, u32, 0xF80) & 1) {
        o->act[0] = 1;
        o->act[1] = 0xC;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 select_actor_secondary8a_when_f80_bit1_clear_candidate(DrawObjFull *o) {
    if (!(FIELD(o, u32, 0xF80) & 1)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 select_actor_secondary8a_from_second_f80_bit1_clear_adapter_candidate(DrawObjFull *o) {
    if (!(FIELD(o, u32, 0xF80) & 1)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

void dispatch_nine_primary_one_states_after_contact_motion_update_candidate(DrawObjFull *o) {
    func_00604750(o, FIELD(o, f32, 0xBCC), FIELD(o, s32, 0xC8C), FIELD(o, f32, 0xBD0), 0x11);
    D_006D6250[o->act[1]](o);
}

void dispatch_variant_e_primary_one_after_shared_target_work_candidate(DrawObjFull *o) {
    func_00604750(o, FIELD(o, f32, 0xBCC), FIELD(o, s32, 0xC8C), FIELD(o, f32, 0xBD0), 0xA);
    D_006D7FB0[o->act[1]](o);
}

void update_actor_5fa_primary_one_target_metric_and_secondary_dispatch_candidate(DrawObjFull *o) {
    func_00604750(o, FIELD(o, f32, 0xBCC), FIELD(o, s32, 0xC8C), FIELD(o, f32, 0xBD0), 0x16);
    D_006D8B80[o->act[1]](o);
}

void dispatch_actor_60f710_primary_one_cached_target_and_thirteen_states_candidate(DrawObjFull *o) {
    func_00604750(o, FIELD(o, f32, 0xBCC), FIELD(o, s32, 0xC8C), FIELD(o, f32, 0xBD0), 0x18);
    D_006DAE50[o->act[1]](o);
}

s32 initialize_action_five_metric_from_71b9c8_and_latch_544_one_flag(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7878[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    }
    return 0;
}

s32 initialize_action_five_metric_from_71b9d0_and_latch_544_one_flag(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7880[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    }
    return 0;
}

s32 initialize_action_five_metric_from_71b9f8_and_latch_544_one_flag(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78A8[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    }
    return 0;
}

s32 service_action_five_metric_variant_71b990_and_recovery_state_seven(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7840[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 7:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 service_action_five_metric_71b9b8_and_recovery_state_eight(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7868[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 8:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 service_action_five_metric_71b9c0_and_recovery_state_seven(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7870[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 7:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 service_action_five_metric_71ba18_and_recovery_state_six(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78C8[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 6:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 service_action_five_metric_71b9f0_until_state_five_publication(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78A0[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

s32 service_action_five_metric_71ba00_until_state_five_publication(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78B0[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

s32 service_action_five_metric_71ba08_until_state_five_publication(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78B8[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

s32 service_action_five_metric_71ba28_until_state_five_publication(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78D8[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

void hide_zero_health_actor_and_publish_authority_event_zero_for_action_four_variant_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        FIELD(o, u8, 0x54F) = 0xA0;
        o->unkBA0 |= 0x1120;
        FIELD(o, u8, 0xD10) = 1;
        o->unk544 = 0;
        Char_SaveStart(o);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode_candidate(o->kind);
        }
        if (is_locally_controlled_actor_candidate(o) == 1) {
            D_0048C007[0] = 1;
            request_class_zero_actor_sound_from_identity_bank_candidate(o, 0);
        }
        break;
    case 1:
        break;
    }
}
void hide_zero_health_actor_and_publish_authority_event_zero_second_entry_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        FIELD(o, u8, 0x54F) = 0xA0;
        o->unkBA0 |= 0x1120;
        FIELD(o, u8, 0xD10) = 1;
        o->unk544 = 0;
        Char_SaveStart(o);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode_candidate(o->kind);
        }
        if (is_locally_controlled_actor_candidate(o) == 1) {
            D_0048C007[0] = 1;
            request_class_zero_actor_sound_from_identity_bank_candidate(o, 0);
        }
        break;
    case 1:
        break;
    }
}

void hide_zero_health_actor_and_publish_authority_event_zero_third_entry_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        FIELD(o, u8, 0x54F) = 0xA0;
        o->unkBA0 |= 0x1120;
        FIELD(o, u8, 0xD10) = 1;
        o->unk544 = 0;
        Char_SaveStart(o);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode_candidate(o->kind);
        }
        if (is_locally_controlled_actor_candidate(o) == 1) {
            D_0048C007[0] = 1;
            request_class_zero_actor_sound_from_identity_bank_candidate(o, 0);
        }
        break;
    case 1:
        break;
    }
}

void sequence_actor_5fa_directional_reaction_motion_then_terminal_or_primary_one_return_candidate_005CB200(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(
            o, choose_actor_5fa_directional_reaction_motion_from_attacker_yaw_and_height_candidate(o));
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (o->unk544 < 0) {
                save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(o, 3, 6);
            } else {
                request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 5);
                activate_actor_animation_track_banks(o);
                save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(o, 1, 2);
            }
        }
        break;
    }
}
void sequence_actor_5fa_directional_reaction_motion_then_terminal_or_primary_one_return_candidate_005CB2D0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(
            o, choose_actor_5fa_directional_reaction_motion_from_attacker_yaw_and_height_candidate(o));
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (o->unk544 < 0) {
                save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(o, 3, 6);
            } else {
                request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 5);
                activate_actor_animation_track_banks(o);
                save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(o, 1, 2);
            }
        }
        break;
    }
}

void sequence_actor_5fa_directional_reaction_motion_then_terminal_or_primary_one_return_candidate_005CB3A0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(
            o, choose_actor_5fa_directional_reaction_motion_from_attacker_yaw_and_height_candidate(o));
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (o->unk544 < 0) {
                save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(o, 3, 6);
            } else {
                request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 5);
                activate_actor_animation_track_banks(o);
                save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(o, 1, 2);
            }
        }
        break;
    }
}
