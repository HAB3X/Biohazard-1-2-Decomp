/* GAME.BIN: roster interrupts, route edge services, action dispatchers with jump tables, state machines, effect spawners and loader helpers. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"

s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, s32 a);
s32 test_selected_resource_template_flag_one_is_absent_candidate(DrawObjFull *o, s32 a);
void DemoCameraRequest(s32 id, s32 bank);
extern u8 D_003065C2[];
void clear_session_byte_3243CD(void);
void clear_float_overlay_state_and_status_candidate(void);
void cancel_profile_fade_and_clear_fullscreen_fade_candidate(void);
void initialize_cutscene_keyed_fullscreen_color_and_clear_track_pointer_candidate(s32 a);
void start_letterbox_alpha_ramp_with_selected_direction_candidate(s32 a, s32 b);
void func_005CD880(void);
void load_two_item_message_tables_then_scenario_map_at_aligned_buffer_tail_candidate(void);
void release_scene_caches_and_auxiliary_services_variant_candidate(void);
void replace_slot_four_with_external5ba1f0_then_request_modes_three_eight_candidate(void);
void clr_shell_work(void);
void clr_item_work(void);
extern DrawObjFull D_00476DD0[];
extern u8 D_0030659C[];
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);

typedef struct {
    u8 unk0[0x10];
    s16 unk10;
    s16 unk12;
    u8 unk14[2];
    s16 unk16;
    u8 unk18;
} RouteEdgeWork;

extern s8 D_006D71B0[];
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next);
s32 test_route_edge_bit_in_node_halfword_offset_six_candidate(u16 row, u8 bit);
s32 test_route_edge_bit_in_node_halfword_offset_zero_candidate(u16 row, u8 bit);
s16 read_record_type_route_wait_parameter_candidate(void *e);
s32 write_actor_roster_status_selected_scenario_flag_candidate(s32 a, s32 b);
s8 sample_first_route_point_with_unrestricted_following_node_candidate(f32 *pos, s8 to, s8 from);
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s8 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c);
u16 func_001ADEF0(s32 n);
void send_type3a_record_state_auxiliary_position_event_candidate(void *e, s32 to, s32 edge, s32 r);
s32 read_record_type_route_auxiliary_parameter_candidate(u8 *r);
void apply_route_edge_auxiliary_value_and_serialize_type30_candidate(u8 id, u8 edge, s32 value);
void cache_parent_xyz_then_animate_two_by_four_uv_grid_after_twenty_two_count_delay(Obj250L *p);
void apply_variant_delayed_render_scalar_ramp_and_two_by_four_uv_sequence(Obj250L *p, f32 *v);
void update_ramp_follow_effect(Obj250L *p, f32 *v);
void animate_follow_variant_six_scalar_y_scale_and_two_looped_parameter_curves(Obj250L *p, f32 *v);
void animate_follow_variant_seven_scalar_y_scale_and_shorter_first_curve_loop(Obj250L *p, f32 *v);
s32 func_00620530(Obj250L *p);
s32 Char_TakeMotionChange(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void toggle_camera_override_mode_one_to_zero_other_modes_to_three_candidate(void);
void choose_actor_ba4_flag800000_from_category_probability_or_default_candidate(DrawObjFull *o);
s32 actor_action_three_default_zero_stub(DrawObjFull *o);
s32 service_action_five_metric_variant_71b990_and_recovery_state_seven(DrawObjFull *o);
s32 service_action_five_secondary_one_two_metric_and_extended_recovery_states(DrawObjFull *o);
s32 service_action_five_high_bit_branch_five_seven_and_six_eight_recovery(DrawObjFull *o);
s32 service_action_five_metric_71b9c0_and_recovery_state_seven(DrawObjFull *o);
s32 service_action_five_metric_71ba18_and_recovery_state_six(DrawObjFull *o);
s32 service_action_five_metric_71b9b8_and_recovery_state_eight(DrawObjFull *o);
s32 service_action_five_flagged_metric_branch_and_recovery_states_six_ten(DrawObjFull *o);
s32 service_action_five_metric_high_bit_to_state_seven_and_six_recovery(DrawObjFull *o);
s32 dispatch_action_five_metric_to_state_four_six_and_five_seven_recovery(DrawObjFull *o);
s32 service_action_five_metric_to_state_three_five_and_four_six_recovery(DrawObjFull *o);
s32 service_action_five_metric_102_and_state_three_publish_ten(DrawObjFull *o);
s32 service_action_five_metric_to_state_ten_and_eleven_recovery(DrawObjFull *o);
s32 initialize_action_five_metric_from_71b9c8_and_latch_544_one_flag(DrawObjFull *o);
s32 initialize_action_five_metric_from_71b9d0_and_latch_544_one_flag(DrawObjFull *o);
s32 service_action_five_metric_71b9f0_until_state_five_publication(DrawObjFull *o);
s32 dispatch_action_five_twelve_states_with_ten_counter_clear_and_eleven_recovery(DrawObjFull *o);
s32 service_action_five_metric_71ba28_until_state_five_publication(DrawObjFull *o);
s32 initialize_action_five_metric_from_71b9f8_and_latch_544_one_flag(DrawObjFull *o);
s32 service_action_five_metric_71ba00_until_state_five_publication(DrawObjFull *o);
s32 service_action_five_metric_71ba08_until_state_five_publication(DrawObjFull *o);
s32 func_00564DC0(DrawObjFull *o);
extern u8 D_00360000[];
extern u8 D_00360001[];
extern u8 D_00360002[];
extern s8 D_003065A7[];
extern u16 D_003065AA[];
extern char D_0070A1E0[];
extern char D_0070A210[];
extern u8 *D_003065F8[];
extern u8 *D_0023BD50;
extern s16 D_0023BB98;
extern s8 D_008B90A3[];
extern u8 D_006DA330[];
extern char *D_0023AAC8;
extern char *D_0023AACC;
void *memset(void *p, s32 c, u32 n);
s32 sprintf(char *dst, const char *fmt, ...);
s32 file_size_query(const char *name);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 load_current_scenario_member_by_name(const char *name, void *buf);
s32 func_005C08C0(u8 *p);
s32 rescache_lookup_current(s32 id);
void set_rgb_palette_entry_and_publish_opaque_color(s32 i);
void initialize_render_state_if_flag_clear_candidate(void);
void flSetRenderState(int state, u32 value);
void tail_alias_texture_palette_residency_list_admission_candidate(s32 n, u32 *tex);
void publish_combined_render_mode_from_two_lookup_tables(s32 a, s32 b);
void emit_textured_sprite_from_signed_halfword_descriptor_candidate(void *d);
s32 get_session_mode_byte(void);
void set_active_font_line_and_glyph_advance_size_candidate(s32 a);
s32 set_active_font_palette_index_word_candidate(s32 a);
void set_active_font_cursor_xy_candidate(s32 x, s32 y);
void set_active_font_packed_rgba_candidate(u32 a);
void func_1B43C0(char *s);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void Char_StartMotion(DrawObjFull *o, s32 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
void ItemSlot_PutAway(u8 i);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void func_34B7D0(s32 a, s32 b, s32 c);
s32 tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate(DrawObjFull *o);
s32 initialize_and_tick_action_four_terminal_motion_1043_or_1044_candidate(DrawObjFull *o);
void enter_zero_health_action_four_and_publish_authority_event_zero_once_candidate(DrawObjFull *o);
s32 Char_StepDeathFall(DrawObjFull *o);
s32 enter_zero_health_stop_then_tick_animation_with_root_delta_cleared_candidate(DrawObjFull *o);
s32 hide_zero_health_actor_and_publish_authority_event_zero_for_action_four_variant_candidate(DrawObjFull *o);
s32 hide_zero_health_actor_and_publish_authority_event_zero_second_entry_candidate(DrawObjFull *o);
s32 hide_zero_health_actor_without_authority_event_zero_publication_candidate(DrawObjFull *o);
s32 hide_zero_health_actor_and_publish_authority_event_zero_third_entry_candidate(DrawObjFull *o);
s32 delegate_terminal_actor_motion_to_directional_response_with_reverse_yaw_vector_candidate(DrawObjFull *o);
s32 enter_zero_health_terminal_actor_and_request_authority_sound_zero_variant_candidate(DrawObjFull *o);
s32 enter_zero_health_terminal_actor_and_request_authority_sound_zero_second_variant_candidate(DrawObjFull *o);
void func_340560(f32 *a, f32 *b, f32 *c);
f32 flvecCalcLength(f32 *v);
extern u32 D_0048AD90[];
extern u32 D_0048AD94[];
extern s8 D_006FC010[];
extern u8 *D_0023BEA4;
extern s16 D_0023AAA0[4];
extern u8 D_006D98A8[];
extern u8 D_006D9580[];
extern u8 D_006D9688[];
extern u8 D_006D96A0[];
extern u8 D_006D9540[][12];
extern u32 D_006D9524[];
void func_005D1B20(void *s, s32 n, u32 color, s32 opaque);
void draw_ui_background_then_fixed_border_candidate(void);
void set_active_font_draw_order_word78_candidate(s32 a);

typedef struct {
    u32 flags;
    u8 unk4[0x40];
} ActionWeaponRow;

extern ActionWeaponRow D_006E5940[];
extern s16 D_003967F4[][0x1E];
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
extern u8 D_006DE480[];
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
extern s32 D_006D81E0[];
extern void *D_006D81E4[];
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void func_005BA250(Obj250L *p);
s32 choose_record_interaction_substate_or_prepare_route_relocation(void *a, void *b);
s32 func_005A1250(void);
s32 publish_fixed_scenario_spawn_xyz_when_record_gate_is_set(void *a, void *b);
s32 initialize_record_route_work_phase_from_flags_candidate(void *a, void *b);
s32 service_record_route_substates_waits_point_progress_and_pose_transitions(void *a, void *b);
s32 advance_record_work_timer_then_latch_class_selected_flag_and_clear_active_byte(void *a, void *b);
s32 publish_fixed_scenario_spawn_xyz_once_when_work_substate_zero(void *a, void *b);
s32 advance_record_route_work_phase_and_select_next_segment_candidate(void *a, void *b);
extern u16 D_0048AFB8[][6];
extern u16 D_003065AC[];
extern u8 D_004747CB[];
void choose_scene_program_1d_plus_descriptor_and_resource_mode_candidate(s32 a);
void choose_scene_program_c_plus_descriptor_and_resource_mode_candidate(s32 a);
extern u8 *D_0023AAD0;
void set_scenario_primary_and_clear_three_subphases_and_timer_candidate(s8 state);
void func_1CFC50(void);
void func_005CFA30(void);
s32 func_005CFB00(void);
void func_005D21E0(void);
void func_1BA7A0(s32 a);
void func_1C0940(s32 a, s32 b);
void func_005D2270(void);
s32 func_1C0C20(void);
void func_005D2240(void);
extern u8 D_0071A05A[];
void func_006050D0(DrawObjFull *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
s32 Thing_PickTarget(DrawObjFull *o, s32 range);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(DrawObjFull *o, s32 a, s32 b);
extern s16 D_0023A7C0[4];
extern u8 D_0023BE2C;
extern u8 D_004BEEF0[];
extern u16 D_0038E77C[];
extern DrawObjFull *D_00360100[];
extern DrawObjFull *D_0023BE04;
void func_0064A530(DrawObjFull *o);
void Char_UpdateFace(DrawObjFull *o);

typedef struct {
    u8 pad0[0xCA4];
    f32 savedPos[3];    /* 0xCA4 */
    f32 delta[3];       /* 0xCB0 */
    s16 count;          /* 0xCBC */
    s16 savedYaw;       /* 0xCBE */
    s16 turn;           /* 0xCC0 */
    u8 saved[4];        /* 0xCC2 */
    s16 savedC;         /* 0xCC6 */
    s16 savedE;         /* 0xCC8 */
    u8 flag;            /* 0xCCA */
} ActorLerp;

void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(DrawObjFull *o, s32 a);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
extern f32 D_006D5E00[][3];
extern s16 D_006D5E40[];
extern s32 D_006D5E50[];
void spawn_yaw_pair_and_surface_adjusted_effect3e_candidate(f32 *pos, s32 yaw, s32 a);
void Job_Clear(void *j);
s32 is_idle(void);
extern u8 D_0048BF9E[];
extern u8 D_0048BFC2[];
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
extern u8 *D_00360104[];
extern u8 D_0048D990[];
extern u8 D_0048CD00[];
extern u8 D_0048C070[];
extern u8 D_0048D994[];
extern u8 D_0048CD04[];
extern u8 D_0048C074[];
void release_ten_secondary_actor_models_and_select_resource_range_candidate(s32 a);
void release_asset_key_range_from_pair_table_candidate(s32 a);
void release_model_and_conditionally_release_node_ownership_candidate(void *m);
void flReleaseMotionSetHandle(u16 h);
void release_all_character_motion_families_and_deactivate_stores_candidate(void);
void zero_init_block_0x640(void *p);
void func_00651040(void);
void func_00687E90(void);
void func_00551DB0(void);
void func_005A9740(void);
void func_00590B60(void);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void func_006AC300(void);
void func_006200C0(void);
void func_00543580(void);
void clear_four_large_callback_records(void);
void clear_contact_registry_and_auxiliary_collision_boundary_candidate(void);
void trim_inactive_model_part_arena_tail_after_highest_marked_span(void);
void flCompact(void);
extern u32 D_0048AC18[];
extern u8 D_47B150[];
s32 actor_primary_transition_disabled_zero_stub_f680(DrawObjFull *o);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
void select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(DrawObjFull *o, s32 a);
void dispatch_linked_sequence_or_timed_fallback_by_secondary_byte(DrawObjFull *o);
s32 refresh_resource_class_and_consume_primary_or_character_action_request(DrawObjFull *o);
/* match: the weapon row index is read as (u16) (the field is s16, the original loads it with lhu). */
s32 interrupt_resource_state_on_quantity_input_loss_or_broad_control_request(DrawObjFull *o);
s32 interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(DrawObjFull *o);
s32 allow_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o);
s32 interrupt_direction_eight_state_on_control_loss_primary_request_or_target_reset(DrawObjFull *o);
s32 interrupt_direction_four_state_on_control_loss_primary_request_or_target_reset(DrawObjFull *o);
s32 leave_resource_action_for_primary_idle_on_extended_control_mask(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_00555BF0(DrawObjFull *o);
s32 enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero(DrawObjFull *o);
s32 actor_action_two_default_zero_stub(DrawObjFull *o);
s32 allow_narrow_action_interrupt_only_when_ce2_bit80_and_control_mask440(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_00555D50(DrawObjFull *o);
s32 select_animation_window_followup_phase_before_narrow_control_interrupt(DrawObjFull *o);
s32 allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F7EC0(DrawObjFull *o);
s32 steer_actor_yaw_in_phasesa_b_and_end_on_request_release_candidate(DrawObjFull *o);
/* match: the flag byte is first read through an integer address, so the store does not share an address register with it. */
s32 gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(DrawObjFull *o);
s32 route_actor_phase2_3_request_release_to_phase5_or_action2f_candidate_005F8110(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F81F0(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F8230(DrawObjFull *o);
s32 end_actor_phase4_when_f80_bit10_released_candidate(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F82E0(DrawObjFull *o);
extern u8 D_0048BF7D[];
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 smooth);
s16 Char_GetHeldWeaponKind(void *o);
s32 select_resource_use_action_from_quantity_class_template_and_character_flags(DrawObjFull *o);
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(DrawObjFull *o);
s32 check_inventory_content_198_and_remove_inactive_first_match(DrawObjFull *o);
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0023BF7C;
s32 get_first_room_owner_with_local_room_fallback_candidate(u16 slot);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(DrawObjFull *o, s32 a, s32 b);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *o, s32 id);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *o, s32 id, f32 blend);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 id, f32 blend);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(DrawObjFull *o, s32 id, f32 blend);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(DrawObjFull *o, s32 id, f32 blend);

typedef struct {
    f32 v[4];
} Quad4;


typedef struct {
    u8 pad0[4];
    Quad4 *src;         /* 0x04 */
} QuadSource;

extern s32 D_0023AB5C[];
extern QuadSource *D_006F4CA4[];
void request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(DrawObjFull *o, s32 motion);
void save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(DrawObjFull *o, s32 primary, s32 secondary);
void choose_actor_5fa_side_step_motion_by_two_bounded_lateral_surface_probes_candidate(DrawObjFull *o, s32 a);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005CC6A0(DrawObjFull *o, s32 motion);
extern u8 D_003AEF55[];
extern s16 D_003AEF56[];
extern u8 D_003AEF84[][0x198];
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
extern u32 D_006E6C70[];
void Char_RunAction(DrawObjFull *o);
void request_room_owner_by_session_mode_candidate(s32 id);
void request_class_zero_actor_sound_from_identity_bank_candidate(DrawObjFull *o, s32 a);
void set_variant_f_action_state_and_initialize_counters_candidate(DrawObjFull *t, s32 a, s32 b);
void func_00829830(DrawObjFull *o, s32 a);
extern u8 D_0071A054[];
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(DrawObjFull *o, s32 a, s32 b);
extern u16 D_006DC3CE[];
extern u16 D_006DC3D6[];
extern u8 D_006DC3C8[];
extern u8 D_006DC3D0[];
void Char_StartMotionRef(DrawObjFull *o, void *m);
void modelcache_bulk_clear_by_flags(s32 flags, s32 a);
void texset_bulk_clear_by_flags(s32 flags, s32 a);
void group_table_free_all(void);
extern DrawObjFull *D_0023BDF4;
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(DrawObjFull *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *t, s32 a);
extern u8 *D_003065F4[];
extern u8 *D_003065FC[];
extern u8 *D_003065DC[];
extern u8 D_0070AA00[];
extern u8 D_0070AA30[];
extern u8 D_0070AA60[];
extern u8 D_0070AA90[];
extern s32 D_006DA2F0[];
void set_current_asset_registry_key_candidate(s32 base);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *buf);
void func_006AB4E0(s32 a);
void func_1D6CF0(void);
void func_34BBC0(s32 a);
f32 func_00341860(f32 x);

/* Everyone has seen the message to its end (offline: we have). */
s32 func_005C0C60(void) {
    s32 i;
    s32 cnt;
    s32 mask;
    s32 n;
    if (is_idle() == 1) {
        if (D_0048BF9E[0] != 0) {
            return 1;
        }
    } else {
        mask = D_0048BF9E[0];
        n = D_0048BFC2[0];
        cnt = 0;
        for (i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                cnt++;
            }
        }
        if (cnt == n) {
            return 1;
        }
    }
    return 0;
}

s32 func_00604690(DrawObjFull *a, s16 idx) {
    DrawObjFull *p = &D_00476DD0[idx];

    if (p->unk1E2 != a->unk1E2) {
        return -1;
    }
    if (Char_IsOutOfGame(p, 0)) {
        return -1;
    }
    if (p->unkBA0 & 8) {
        return -1;
    }
    if (test_actor_category_two_substate_forty_one_candidate(p)) {
        return -1;
    }
    if (p->unk54F == 10) {
        return -1;
    }
    return 1;
}

void func_005BB110(s32 mode, s32 a) {
    u8 flags;

    switch (mode) {
    case 1:
        flags = 1;
        break;
    case 4:
        flags = 5;
        break;
    case 2:
        flags = 7;
        break;
    default:
        return;
    }
    modelcache_bulk_clear_by_flags(flags, a);
    texset_bulk_clear_by_flags(flags, a);
    if (mode == 4 || mode == 2) {
        group_table_free_all();
    }
    flCompact();
}

void func_005758E0(void) {
    DrawObjFull *p;

    for (p = D_0023BDF4; p != NULL; p = p->next) {
        if (p->active != 0 && p->kind == 0x34) {
            if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(p)) {
                p->act[0] = 2;
                p->act[1] = 3;
                p->act[2] = 0;
                *(s16 *)((u8 *)p + 0xC) = 0x2D;
                FIELD(p, u8, 0x115) |= 1;
                FIELD(p, u8, 0xC37) = 1;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(p, 0x14);
            }
            return;
        }
    }
}

void func_005CF940(void) {
    u8 *buf;
    u8 *end;
    s32 *slot;
    s32 i;

    set_current_asset_registry_key_candidate(0x2600);
    buf = D_003065DC[0];
    end = (u8 *)((u32)buf + 0x100000);
    if (gfx_decode_image_dispatch((const char *)D_0070AA00, buf, 1, 0)) {
        lz_decompress_halfwords(buf, end);
        slot = (s32 *)(D_0023BEA4 + 0xC);
        for (i = 0; i < 6; i++, slot++) {
            rescache_alloc_load_variantA(0x2600 + i, end + D_006DA2F0[i]);
            *slot = rescache_lookup_current(0x2600 + i);
        }
        D_0048BF60.unkAE = 0;
        D_0048BF60.unkAC = 0;
        D_0048BF60.unkAD = 0;
        D_0048BF60.unk28 = 0;
        D_0048BF60.unkCA = 0;
        func_006AB4E0(0);
    }
}

void func_005CFA30(void) {
    s32 n;

    D_0023BEA4 = D_003065F4[0];
    memset(D_0023BEA4, 0, 0x540);
    func_005CF940();
    FIELD(D_0023BEA4, u8 *, 0x4C) = D_003065FC[0];
    n = gfx_decode_image_dispatch((const char *)D_0070AA30, FIELD(D_0023BEA4, u8 *, 0x4C), 1, 0);
    FIELD(D_0023BEA4, u8 *, 0x90) = FIELD(D_0023BEA4, u8 *, 0x4C) + n;
    n = gfx_decode_image_dispatch((const char *)D_0070AA60, FIELD(D_0023BEA4, u8 *, 0x90), 1, 0);
    FIELD(D_0023BEA4, u8 *, 0xB4) = FIELD(D_0023BEA4, u8 *, 0x90) + n;
    gfx_decode_image_dispatch((const char *)D_0070AA90, FIELD(D_0023BEA4, u8 *, 0xB4), 1, 0);
    func_1D6CF0();
    func_34BBC0(0);
}

s32 interrupt_resource_state_on_quantity_input_loss_or_broad_control_request(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (D_006E5940[(u16)o->unkCA8].flags & 8) {
        f = FIELD(o, u32, 0xF80);
        if (!(f & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (!(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (D_003967F4[o->unkC7C][0] == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if ((FIELD(o, u8, 0xCE2) & 0x80) != 0) {
        if ((FIELD(o, u32, 0xF80) & 0xB3F) != 0) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (D_006E5940[(u16)o->unkCA8].flags & 8) {
        f = FIELD(o, u32, VER(0xF80, 0xF90));
        if (!(f & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (!(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (D_003967F4[o->unkC7C][0] == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if ((FIELD(o, u8, VER(0xCE2, 0xCEA)) & 0x80) != 0) {
        if ((FIELD(o, u32, VER(0xF80, 0xF90)) & 0x440) == 0) {
            return 0;
        }
        if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 interrupt_to_c4_on_roster_c3_phase_two_else_consume_twenty_metric_units(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] == 2) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 0x14;
        break;
    case 1:
    case 2:
        old = o->unkCDD;
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        if ((s8)o->unkCDD <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else if ((s8)o->unkCDD != old) {
            o->act[2] = 1;
        }
        break;
    }
    return 0;
}

s32 interrupt_on_early_roster_c3_else_consume_metric_with_old_zero_timeout(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] < 3) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 0x3C;
        FIELD(o, s16, 0x12) = D_0030659C[0] ? 0x258 : 0x4B0;
        break;
    case 1:
    case 2:
        old = o->unkCDD;
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        if ((s8)o->unkCDD <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        if ((s8)o->unkCDD != old) {
            o->act[2] = 1;
        }
        if (FIELD(o, s16, 0x12)-- == 0) {
            o->act[0] = 1;
            o->act[1] = 0xCA;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 coordinate_phase_two_against_eight_roster_actor_states_c4_c5_c8_c9(DrawObjFull *o) {
    u8 i;

    if (o->act[2] != 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->act[0] == 1) {
            switch (p->act[1]) {
            case 0xC4:
                o->act[2]++;
                serialize_actor_state_message_candidate(o, 1);
                return 1;
            case 0xC5:
            case 0xC8:
            case 0xC9:
                return 1;
            }
        }
    }
    o->act[2] = 0xFF;
    return 1;
}

s32 consume_control_requests_then_choose_d0_d1_or_primary_three_state14(DrawObjFull *o) {
    u32 f;

    if (actor_primary_transition_disabled_zero_stub_f680(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    f = FIELD(o, u32, VER(0xF80, 0xF90));
    if (f & 8) {
        o->act[0] = 1;
        o->act[1] = 0xD0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (f & 4) {
        o->act[0] = 1;
        o->act[1] = 0xD1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (FIELD(o, u32, VER(0xF78, 0xF88)) & 0x440) {
        o->act[0] = 3;
        o->act[1] = 0x14;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
    return 0;
}

void wait_for_actor_states_d7_d8_then_link_model_sequence_or_start_global_fallback(DrawObjFull *o) {
    DrawObjFull *p;

    if (D_0048AC18[0] & 0x4000000) {
        o->visible = 0;
    } else {
        o->visible = 1;
    }
    for (p = D_00476DD0; (u8 *)p < D_47B150; p++) {
        if (p->act[0] == 1 && (p->act[1] == 0xD7 || p->act[1] == 0xD8)) {
            o->visible = 1;
            FIELD(o, DrawObjFull *, 0x24) = p;
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(o, 0);
            activate_actor_animation_track_banks(o);
            dispatch_linked_sequence_or_timed_fallback_by_secondary_byte(o);
            return;
        }
    }
    if (D_0048AD90[0] & 0x8000000) {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        FIELD(o, s16, 0xE) = 0x88;
        FIELD(o, s16, 0x10) = 0x41;
        select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(o, 2);
    }
}

void select_actor_resource_action_exit_by_locality_and_flag2_candidate(DrawObjFull *o) {
    if (o->kind == D_0048BF7D[0] || o->type == 1) {
        if (!(D_006E5940[(u16)o->unkCA8].flags & 2)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            update_local_actor_resource_pose_pitch_candidate(o, 1);
            o->act[0] = 2;
            o->act[1] = 9;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
    } else {
        o->act[0] = 2;
        o->act[1] = 7;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
}

s32 refresh_resource_class_and_consume_primary_or_character_action_request(DrawObjFull *o) {
    o->unkCA8 = Char_GetHeldWeaponKind(o);
    o->unkBA4 &= ~0x800;
    if (!(o->ctrl.cur & 0x440)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x20) {
        if (!(D_006E5940[(u16)o->unkCA8].flags & 2)) {
            update_local_actor_resource_pose_pitch_candidate(o, 0);
            if (select_resource_use_action_from_quantity_class_template_and_character_flags(o)) {
                return 1;
            }
        }
    }
    if (o->ctrl.pressed & 0x10) {
        if (enter_character_specific_secondary_action_fourteen_to_twentyseven(o)) {
            o->unkBA4 &= ~0x800;
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(DrawObjFull *o) {
#ifdef VERSION_F2
    switch (FIELD(o, u8, 0xBB0)) {
#else
    switch (FIELD(o, u8, 0xB98)) {
#endif
    case 0:
        o->act[0] = 2;
#ifdef VERSION_F2
        o->act[1] = 0x1E;
#else
        o->act[1] = 0x14;
#endif
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 1:
        o->act[0] = 2;
#ifdef VERSION_F2
        o->act[1] = 0x1F;
#else
        o->act[1] = 0x15;
#endif
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 2:
        o->act[0] = 2;
#ifdef VERSION_F2
        o->act[1] = 0x20;
#else
        o->act[1] = 0x16;
#endif
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 3:
        o->act[0] = 2;
#ifdef VERSION_F2
        o->act[1] = 0x21;
#else
        o->act[1] = 0x17;
#endif
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 4:
        if (check_inventory_content_198_and_remove_inactive_first_match(o)) {
            o->act[0] = 2;
#ifdef VERSION_F2
            o->act[1] = 0x22;
#else
            o->act[1] = 0x18;
#endif
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 5:
        o->act[0] = 2;
#ifdef VERSION_F2
        o->act[1] = 0x23;
#else
        o->act[1] = 0x19;
#endif
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 6:
        o->act[0] = 2;
#ifdef VERSION_F2
        o->act[1] = 0x24;
#else
        o->act[1] = 0x1A;
#endif
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F2
        o->act[3] = 0;
#endif
        return 1;
    case 7:
        o->act[0] = 2;
#ifdef VERSION_F2
        o->act[1] = 0x25;
#else
        o->act[1] = 0x1B;
#endif
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s8 admit_route_node_progress_from_numeric_node_and_scenario_flag_mask(s8 n) {
    s8 r = 0;

    switch (n) {
    case 1:
        if (D_0048AD94[0] & 0x4000) {
            r = 1;
        }
        break;
    case 5:
        if (D_0048AD94[0] & 0x8000) {
            r = 1;
        }
        break;
    case 0xB:
        if (D_0048AD94[0] & 0x10000) {
            r = 1;
        }
        break;
    case 0xD:
        if (D_0048AD94[0] & 0x400000) {
            r = 1;
        }
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

void func_005D2270(void) {
    u32 tex;

    tex = rescache_lookup_current(0x2600);
    if (tex != 0) {
        set_rgb_palette_entry_and_publish_opaque_color(0);
        initialize_render_state_if_flag_clear_candidate();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
        flSetRenderState(4, tex);
        publish_combined_render_mode_from_two_lookup_tables(4, 5);
        emit_textured_sprite_from_signed_halfword_descriptor_candidate(D_006DA330);
        if (get_session_mode_byte() == 1) {
            if (D_0048BF60.unkA6 == 0 || D_0048BF60.unkA7 == 0) {
                if (D_008B90A3[0] == 0) {
                    set_active_font_line_and_glyph_advance_size_candidate(0x14);
                    set_active_font_palette_index_word_candidate(0);
                    set_active_font_cursor_xy_candidate(0x46, 0x168);
                    set_active_font_packed_rgba_candidate(0x80008000);
                    func_1B43C0(D_0023AAC8);
                    func_1B43C0(D_0023AACC);
                }
            }
        }
    }
}

/* match: one local holds both the file size and the load result (kept in s0 across the calls). */
s32 func_005BCD80(void) {
    char name[0x80];
    s32 n;

    if (D_0023BB98 != 1) {
        D_0023BD50 = D_003065F8[0] + 0x40000;
        memset(name, 0, 0x80);
        if (D_003065A7[0] == 0) {
            sprintf(name, D_0070A1E0, D_003065AA[0], D_00360000[0], D_00360001[0], D_00360002[0] + 0x61);
            n = file_size_query(name);
            if (gfx_decode_image_dispatch(name, D_0023BD50, 1, n) == 0) {
                return 1;
            }
        } else {
            sprintf(name, D_0070A210, D_00360000[0], D_00360001[0], D_00360002[0] + 0x61);
            n = load_current_scenario_member_by_name(name, D_0023BD50);
            if (n == 0) {
                return 1;
            }
        }
        *(s32 *)(D_0023BD50 + n) = -1;
    }
    return func_005C08C0(D_0023BD50);
}

/* match: the motion handle is held in an s32 local so the call argument is masked as in the original. */
void func_005BC690(void) {
    s32 i;
    u8 *p;
    s32 h;

    release_ten_secondary_actor_models_and_select_resource_range_candidate(0);
    release_asset_key_range_from_pair_table_candidate(0x10);
    p = D_00360104[0];
    for (i = 0; i < 16; i++, p += 0x11A0) {
        if (FIELD(p, s32, 0x878) != 0) {
            release_model_and_conditionally_release_node_ownership_candidate(p + 0x70);
            h = FIELD(p, u16, 0x1170);
            if (h != 0) {
                flReleaseMotionSetHandle(h);
            }
        }
    }
    release_all_character_motion_families_and_deactivate_stores_candidate();
    zero_init_block_0x640(D_0048D994);
    D_0048D990[0] = 0;
    D_0048D990[1] = 0;
    zero_init_block_0x640(D_0048CD04);
    D_0048CD00[0] = 0;
    D_0048CD00[1] = 0;
    zero_init_block_0x640(D_0048C074);
    D_0048C070[0] = 0;
    D_0048C070[1] = 0;
    func_00651040();
    func_00687E90();
    func_00551DB0();
    func_005A9740();
    func_00590B60();
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    func_006AC300();
    func_006200C0();
    func_00543580();
    clear_four_large_callback_records();
    clear_contact_registry_and_auxiliary_collision_boundary_candidate();
    trim_inactive_model_part_arena_tail_after_highest_marked_span();
    flCompact();
}

void func_005DD110(DrawObjFull *o) {
    DrawObjFull *t = FIELD(o, DrawObjFull *, 0x24);

    if (t != NULL) {
        FIELD(o, u8, 0xBA5) = 1;
        FIELD(o, u8, 0xC82) = 1;
        FIELD(o, u8, 0x32) = 0xFF;
        FIELD(o, u32, 0xC94) |= 0x301;
        switch (o->act[1]) {
        case 0:
            o->act[1]++;
            o->visible = 0;
            FIELD(o, s16, 0x544) = 0;
            func_006050D0(o);
            FIELD(o, u8, 0xC2B) = 0;
            D_0071A05A[o->unkB98 * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
            break;
        case 1:
            if (FIELD(o, u8, 0xC2B) != 0) {
                o->act[1]++;
            }
            break;
        case 2:
            if (--FIELD(o, s16, 0xE) < 0) {
                if (Thing_PickTarget(o, 0xFA) != 0 && t != NULL && !(FIELD(t, u32, 0xBA0) & 0x2000000)) {
                    save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(o, 2, 2);
                } else {
                    save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(o, 1, 0);
                }
            }
            break;
        }
    }
}

void func_00547530(DrawObjFull *o) {
    u8 *a;
    u8 *row;
    s32 v;

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->unkC = o->unkE = D_0023A7C0[FIELD(o, s8, 0x13C)];
        o->unkC = o->unkE = FIELD(o, s8, 0x13C);
    case 1:
        if (--*(s16 *)o->unk10 <= 0) {
            o->act[0]++;
            *(s16 *)o->unk10 = 0;
        } else {
            break;
        }
    case 2:
        if (o->unkC <= 0) {
            o->unkC = o->unkE;
            a = &FIELD(o, u8, 0x13F);
            ++*a;
            if (FIELD(o, u8, 0x13F) > FIELD(o, u8, 0x13E)) {
                *a = FIELD(o, u8, 0x13D);
            }
            row = D_004BEEF0 + D_0038E77C[FIELD(o, u8, 0x13B)] * 0x4C;
            v = rescache_lookup_current((D_0023BE2C << 7) + 0x1800 + *a);
            if (v != 0) {
                FIELD(row, s32, 0x44) = v;
            }
        }
        o->unkC--;
        break;
    }
}

void func_005D0370(void) {
    flSetRenderState(0x6C, 0);
    func_005D1B20(D_006D98A8, 1, 0x30000060, 0);
    draw_ui_background_then_fixed_border_candidate();
    flSetRenderState(0x6C, 0);
    func_005D1B20(D_006D98A8, 1, 0, 0);
    func_005D1B20(D_006D9580, 0x16, -1, 0);
    func_005D1B20(D_006D9688, 2, 0xFFB712FF, 0);
    func_005D1B20(D_006D96A0, 0xA, -1, 0);
    func_005D1B20(D_006D9540[FIELD(D_0023BEA4, s32, 0x1CC)], 1, -1, 1);
    set_active_font_draw_order_word78_candidate(-2);
    set_active_font_line_and_glyph_advance_size_candidate(0x12);
    set_active_font_palette_index_word_candidate(0);
    set_active_font_packed_rgba_candidate(D_006D9524[0]);
    set_active_font_cursor_xy_candidate(D_0023AAA0[0], D_0023AAA0[1]);
    func_1B43C0((char *)D_0023BEA4 + 0x320);
    set_active_font_cursor_xy_candidate(D_0023AAA0[2], D_0023AAA0[3]);
    func_1B43C0((char *)D_0023BEA4 + 0x360);
}

void func_005D74E0(DrawObjFull *o) {
    FIELD(o, u16, 0x54A) |= 5;
    FIELD(o, u8, 0xBA5) = 1;
    FIELD(o, u8, 0xC82) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        break;
    case 1:
        if (D_0048BF7D[0] == get_first_room_owner_with_local_room_fallback_candidate(o->unk1E2)) {
            if (D_0071A05E[o->unkB98 * 0x60] != 0) {
                o->act[2]++;
                o->unkE = (s16)D_0071A071[o->unkB98 * 0x60] * 60 / D_0023BF7C;
            }
        }
        break;
    case 2:
        if (--o->unkE < 0) {
            FIELD(o, u8, 0xC2B) = 4;
            D_0071A05A[o->unkB98 * 0x60] = 4;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(o, 5, 3);
        }
        break;
    }
}

s32 override_actor_motion_for_flag80_candidate(DrawObjFull *o, s16 id) {
    switch (id) {
    case 0x2050:
    case 0x2002:
    case 0x2051:
        if (FIELD(o, u16, 0x1F2) != D_006DC3CE[0]) {
            Char_StartMotionRef(o, D_006DC3C8);
        }
        return 1;
    case 0x2003:
    case 0x2005:
    case 0x2010:
    case 0x2011:
    case 0x2012:
    case 0x2013:
    case 0x2014:
    case 0x2015:
        if (FIELD(o, u16, 0x1F2) != D_006DC3D6[0]) {
            Char_StartMotionRef(o, D_006DC3D0);
        }
        return 1;
    }
    return 0;
}

s32 dispatch_actor_resource_operation_by_family_and_mode_candidate(void *a, void *b, u8 kind, u8 mode) {
    s32 r = 0;

    if (mode == 0) {
        switch (kind) {
        case 0:
            r = choose_record_interaction_substate_or_prepare_route_relocation(a, b);
            break;
        case 1:
            r = func_005A1250();
            break;
        case 2:
            r = publish_fixed_scenario_spawn_xyz_when_record_gate_is_set(a, b);
            break;
        case 3:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (mode == 1) {
        switch (kind) {
        case 0:
            r = service_record_route_substates_waits_point_progress_and_pose_transitions(a, b);
            break;
        case 1:
            r = advance_record_work_timer_then_latch_class_selected_flag_and_clear_active_byte(a, b);
            break;
        case 2:
            r = publish_fixed_scenario_spawn_xyz_once_when_work_substate_zero(a, b);
            break;
        case 3:
            r = advance_record_route_work_phase_and_select_next_segment_candidate(a, b);
            break;
        }
    }
    return r;
}

s32 publish_next_route_node_transition_after_edge_lookup_and_optional_resampling(u8 *e, RouteEdgeWork *w, s8 to) {
    f32 pos[3];
    s8 edge;
    s8 from;
    s8 a;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(e[0x22], to, &edge) < 0) {
        return 0;
    }
    w->unk18 = 0;
    write_actor_roster_status_selected_scenario_flag_candidate(e[0], 1);
    from = e[0x22];
    a = D_006D71B0[to];
    w->unk16 = sample_first_route_point_with_unrestricted_following_node_candidate(pos, to, from);
    if (a >= 0 && w->unk16 >= 0) {
        w->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, to, a, from);
        w->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, to, a, from, (s8)w->unk10);
    }
    send_type3a_record_state_auxiliary_position_event_candidate(e, (u8)to, (u8)edge, (s16)(func_001ADEF0(1) & 7));
    return 1;
}

s32 wait_for_route_edge_then_transition_or_return_blocked_with_type_wait(u8 *e, RouteEdgeWork *w, s8 to) {
    s8 from = e[0x22];
    s32 r = 0;
    u8 edge;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(from, to, (s8 *)&edge) < 0) {
        return 0;
    }
    if (--w->unk12 <= 0) {
        if (test_route_edge_bit_in_node_halfword_offset_six_candidate((u16)from, edge) != 0 || test_route_edge_bit_in_node_halfword_offset_zero_candidate((u16)from, edge) != 0) {
            w->unk12 = read_record_type_route_wait_parameter_candidate(e);
            r = -1;
        } else if (publish_next_route_node_transition_after_edge_lookup_and_optional_resampling(e, w, to) != 0) {
            r = 1;
        }
    }
    return r;
}

s32 service_bidirectional_route_edge_auxiliary_updates_before_node_transition(u8 *e, RouteEdgeWork *w, s8 to) {
    s8 from = e[0x22];
    s32 r = 0;
    u8 edgeA;
    u8 edgeB;
    s32 aux;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(from, to, (s8 *)&edgeA) < 0) {
        return 0;
    }
    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(to, from, (s8 *)&edgeB) < 0) {
        return 0;
    }
    if (--w->unk12 <= 0) {
        aux = (s16)read_record_type_route_auxiliary_parameter_candidate(e);
        w->unk12 = read_record_type_route_wait_parameter_candidate(e);
        apply_route_edge_auxiliary_value_and_serialize_type30_candidate(from, edgeA, aux);
        apply_route_edge_auxiliary_value_and_serialize_type30_candidate(to, edgeB, aux);
    }
    if (test_route_edge_bit_in_node_halfword_offset_six_candidate((u16)to, edgeA) == 0 && test_route_edge_bit_in_node_halfword_offset_zero_candidate((u16)to, edgeA) == 0) {
        if (publish_next_route_node_transition_after_edge_lookup_and_optional_resampling(e, w, to) != 0) {
            r = 1;
        }
    }
    return r;
}

void hide_secondary_actor_until_long_room_wait_then_publish_reentry_state_two_candidate(DrawObjFull *o) {
    FIELD(o, u16, 0x54A) |= 0x1F;
    o->visible = 0;
    FIELD(o, u8, 0xC82) = 1;
    switch (o->act[2]) {
    case 0:
        if (D_006FC010[o->unk1E2] > 0) {
            o->act[2]++;
            o->unkE = 0xE10 / D_0023BF7C;
            D_0071A054[o->unkB98 * 0x60] = 0;
        } else {
            o->act[2] = 0xFF;
        }
        break;
    case 1:
        if (--o->unkE < 0) {
            FIELD(o, u8, 0xC2B) = 2;
            D_0071A05A[o->unkB98 * 0x60] = 2;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 5, 1);
        }
        break;
    }
}

/* match: the slot halfword is addressed index first, `(k << 1) + (s32)o + 0xBF8`; the result is u8 so the exits share one move. */
u8 choose_nearest_resource_action_or_cached_same_room_related_actor(DrawObjFull *o) {
    u8 nearest;
    u8 r = 0;
    s8 k;
    DrawObjFull *p;

    if (o->act[1] >= 8) {
        return 0;
    }
    nearest = ItemObj_FindNearestPickup((f32 *)((u8 *)o + 0x38), (f32 *)((u8 *)o + 0xD00));
    if (nearest != 0) {
        save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 1, 8);
        FIELD(o, u8, 0xC38) = nearest;
        r = 1;
        o->act[3] = nearest;
    } else {
        k = FIELD(o, s8, 0xD32);
        if (k != 0xFF) {
            if (D_00476DD0[k].active != 0 && D_00476DD0[k].visible != 0 && o->unk1E2 == D_00476DD0[k].unk1E2) {
                p = &D_00476DD0[k];
                FIELD(o, DrawObjFull *, 0x24) = p;
                FIELD(o, u8, 0xC25) = 0;
                FIELD(o, u8, 0xC26) = k;
                *(s16 *)((k << 1) + (s32)o + 0xBF8) = 0x1FFF;
                r = 1;
            }
        }
    }
    return r;
}

s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(DrawObjFull *o) {
    if (o->visible == 0) {
        return 1;
    }
    if (o->unkBA0 & 0x178) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 0;
    }
    switch (o->unk54F) {
    case 8:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x27:
    case 0x2B:
    case 0x30:
    case 0x31:
        return 1;
    }
    return 0;
}

s32 route_actor_phase2_3_request_release_to_phase5_or_action2f_candidate_005F8110(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        f = o->ctrl.cur;
        if (!(f & 0x10) || !(f & 0x440)) {
            o->act[2] = 5;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 3:
        f = o->ctrl.cur;
        if (!(f & 0x10) || !(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
    return 0;
}

/* match: the selected-resource byte is stored through an integer address (no shared address register with the later compare). */
s32 start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate(DrawObjFull *o, u8 *m) {
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 1)) {
        return 1;
    }
    switch ((u8)test_selected_resource_template_flag_one_is_absent_candidate(o, m[0])) {
    case 0:
        if ((o->unkBA0 & 0x1B8) == 0 && o->act[1] != 0x2F) {
            *(u8 *)((s32)o + 0xC7F) = m[0];
            FIELD(o, u16, 0xD92) |= 0x40;
            o->act[0] = 1;
            o->act[1] = 0x2F;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            if (o->unkC7C != FIELD(o, u8, 0xC7F)) {
                DemoCameraRequest(6, 0);
            }
        }
        break;
    case 1:
    case 2:
        break;
    }
    return 1;
}

s32 gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(DrawObjFull *o) {
    u8 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 4:
        if (FIELD(o, u32, VER(0xBAC, 0xBC4)) >= D_006E6C70[o->unkB98]) {
            o->act[2] = 0xFF;
        } else if (!(o->ctrl.cur & 0x10)) {
            o->act[2] = 0xFF;
        }
        break;
    case 5:
        if (FIELD(o, u32, VER(0xBAC, 0xBC4)) < D_006E6C70[o->unkB98]) {
            f = *(u8 *)((s32)o + VER(0xCE2, 0xCEA));
            if ((f & 0x80) && (f & 0x40)) {
                FIELD(o, u8, VER(0xCE2, 0xCEA)) = f | 0x20;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                Char_RunAction(o);
                return 1;
            }
        }
        break;
    }
    return 0;
}

void enter_zero_health_action_four_and_publish_authority_event_zero_once_candidate(DrawObjFull *o) {
    FIELD(o, u16, 0x54A) |= 0x1F;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->unk54F = 0xA0;
            o->unkBA0 |= 0x120;
            FIELD(o, u8, 0xD10) = 1;
            FIELD(o, s16, 0x544) = 0;
            Char_SaveStart(o);
            FIELD(o, u32, 0x4E4) = 0;
            FIELD(o, u32, 0x4E8) = 0;
            FIELD(o, u32, 0x4EC) = 0;
            if (o->type == 0) {
                request_room_owner_by_session_mode_candidate(o->kind);
            }
            if (is_locally_controlled_actor_candidate(o) == 1) {
                D_0048BF60.unkA7 = 1;
                request_class_zero_actor_sound_from_identity_bank_candidate(o, 0);
            }
            break;
        case 1:
            break;
        }
    }
}

void hide_variant_f_actor_on_scenario1c_room21_phase6_candidate(DrawObjFull *o) {
    if (o->visible != 0) {
        if (o->act[0] == 5 && o->act[1] == 0xA) {
            return;
        }
        if (D_003065AA[0] == 0x1C && D_003065AC[0] == 0x21 && D_003AEF55[0] == 6) {
            o->visible = 0;
            FIELD(o, u8, 0xC2B) = 0xB;
            D_0071A05A[o->unkB98 * 0x60] = 0xB;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate(o, 5, 0xA);
        }
    }
}

void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o) {
    if (is_idle() != 0 && FIELD(o, u8, 0xABA) != 0 && o->type == 0 && o->kind != 0) {
        FIELD(o, u8, 0xBD0) = 0;
        func_00829830(o, 1);
        if (o->unk1E2 != D_003065AC[0]) {
            o->visible = 0;
            o->unkBA4 &= 0xFFFF3FFF;
            FIELD(o, u32, 0xCEC) = 0;
            FIELD(o, u32, 0xCF0) = 0;
            FIELD(o, s32, 0xCE8) = -1;
        }
        o->unkBA0 &= 0xFFFEFFFF;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
}

s32 admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(DrawObjFull *o) {
    if (!(o->unkBA0 & 2)) {
        return 0;
    }
    if (o->unkBA4 & 0x10000) {
        return 0;
    }
    switch (o->unk54F) {
    case 0x1A:
        if (o->act[1] == 0x34) {
            break;
        }
    case 1:
    case 2:
    case 3:
    case 7:
    case 0x2E:
    case 0x2F:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    }
    return 0;
}

s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o) {
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->type == 0 && is_idle() == 1 && FIELD(o, u8, 0xFF0) != 0) {
        switch (o->act[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0xA:
        case 0xB:
            return 0;
        default:
            return 1;
        }
    }
    switch (o->act[1]) {
    case 0x1A:
    case 0x34:
    case 0x4A:
    case 0x6D:
    case 0x74:
    case 0x81:
    case 0x98:
    case 0xA3:
    case 0xC5:
    case 0xCD:
        return 1;
    }
    return 0;
}

void dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers(Obj250L *p) {
    switch (p->unk4) {
    case 0:
        cache_parent_xyz_then_animate_two_by_four_uv_grid_after_twenty_two_count_delay(p);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        apply_variant_delayed_render_scalar_ramp_and_two_by_four_uv_sequence(p, &p->unkF0);
        break;
    case 5:
        update_ramp_follow_effect(p, &p->unkF0);
        break;
    case 6:
        animate_follow_variant_six_scalar_y_scale_and_two_looped_parameter_curves(p, &p->unkF0);
        break;
    case 7:
        animate_follow_variant_seven_scalar_y_scale_and_shorter_first_curve_loop(p, &p->unkF0);
        break;
    default:
        func_00620530(p);
        break;
    }
}

s32 actor_action_five_primary_dispatch(DrawObjFull *o) {
    s32 r;

    if ((r = Char_TakeMotionChange(o)) != 0) {
        o->unkBA4 |= 4;
        return r;
    }
    if (is_locally_controlled_actor_candidate(o) == 1) {
        toggle_camera_override_mode_one_to_zero_other_modes_to_three_candidate();
    }
    if (o->act[2] == 0) {
        choose_actor_ba4_flag800000_from_category_probability_or_default_candidate(o);
    }
    switch (o->act[1]) {
    case 0:
        return service_action_five_metric_variant_71b990_and_recovery_state_seven(o);
    case 1:
        return service_action_five_secondary_one_two_metric_and_extended_recovery_states(o);
    case 2:
        return service_action_five_secondary_one_two_metric_and_extended_recovery_states(o);
    case 3:
        return service_action_five_high_bit_branch_five_seven_and_six_eight_recovery(o);
    case 4:
        return service_action_five_metric_71b9c0_and_recovery_state_seven(o);
    case 5:
        return service_action_five_metric_71ba18_and_recovery_state_six(o);
    case 6:
        return service_action_five_metric_71b9b8_and_recovery_state_eight(o);
    case 7:
        return service_action_five_flagged_metric_branch_and_recovery_states_six_ten(o);
    case 8:
        return service_action_five_metric_high_bit_to_state_seven_and_six_recovery(o);
    case 9:
        return dispatch_action_five_metric_to_state_four_six_and_five_seven_recovery(o);
    case 10:
        return service_action_five_metric_to_state_three_five_and_four_six_recovery(o);
    case 11:
        return service_action_five_metric_102_and_state_three_publish_ten(o);
    case 12:
        return service_action_five_metric_to_state_ten_and_eleven_recovery(o);
    case 13:
        return initialize_action_five_metric_from_71b9c8_and_latch_544_one_flag(o);
    case 14:
        return initialize_action_five_metric_from_71b9d0_and_latch_544_one_flag(o);
    case 15:
        return service_action_five_metric_71b9f0_until_state_five_publication(o);
    case 16:
        return dispatch_action_five_twelve_states_with_ten_counter_clear_and_eleven_recovery(o);
    case 17:
        return service_action_five_metric_71ba28_until_state_five_publication(o);
    case 18:
        return initialize_action_five_metric_from_71b9f8_and_latch_544_one_flag(o);
    case 19:
        return service_action_five_metric_71ba00_until_state_five_publication(o);
    case 20:
        return service_action_five_metric_71ba08_until_state_five_publication(o);
    case 21:
        return func_00564DC0(o);
    default:
        return actor_action_three_default_zero_stub(o);
    }
}

s32 actor_action_two_primary_dispatch(DrawObjFull *o) {
    s32 r;

    if ((r = Char_TakeMotionChange(o)) != 0) {
        o->unkBA4 |= 4;
        return r;
    }
    switch (o->act[1]) {
    case 0:
        return refresh_resource_class_and_consume_primary_or_character_action_request(o);
    case 1:
        return apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o);
    case 2:
        return interrupt_resource_state_on_quantity_input_loss_or_broad_control_request(o);
    case 3:
        return interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(o);
    case 4:
        return allow_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(o);
    case 5:
        return interrupt_direction_eight_state_on_control_loss_primary_request_or_target_reset(o);
    case 6:
        return interrupt_direction_four_state_on_control_loss_primary_request_or_target_reset(o);
    case 7:
        return leave_resource_action_for_primary_idle_on_extended_control_mask(o);
    case 8:
        return actor_category_zero_transition_predicate_candidate_00555BF0(o);
    case 9:
        return enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero(o);
    case 10:
        return actor_action_two_default_zero_stub(o);
    case 11:
        return allow_narrow_action_interrupt_only_when_ce2_bit80_and_control_mask440(o);
    case 12:
        return actor_category_zero_transition_predicate_candidate_00555D50(o);
    case 13:
        return select_animation_window_followup_phase_before_narrow_control_interrupt(o);
    case 14:
        return interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(o);
    case 15:
        return allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(o);
    case 16:
        return allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(o);
    case 17:
        return interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(o);
    case 18:
        return actor_action_two_default_zero_stub(o);
    case 19:
        return actor_action_two_default_zero_stub(o);
    case 20:
        return actor_category_zero_transition_predicate_candidate_005F7EC0(o);
    case 21:
        return steer_actor_yaw_in_phasesa_b_and_end_on_request_release_candidate(o);
    case 22:
        return gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(o);
    case 23:
        return route_actor_phase2_3_request_release_to_phase5_or_action2f_candidate_005F8110(o);
    case 24:
        return actor_category_zero_transition_predicate_candidate_005F81F0(o);
    case 25:
        return actor_category_zero_transition_predicate_candidate_005F8230(o);
    case 26:
        return end_actor_phase4_when_f80_bit10_released_candidate(o);
    case 27:
        return actor_category_zero_transition_predicate_candidate_005F82E0(o);
    default:
        return actor_action_two_default_zero_stub(o);
    }
}

void actor_action_four_secondary_dispatch(DrawObjFull *o) {
    o->unkBA0 |= 0x20000;
    if (o->unkC7C != 0) {
        ItemSlot_PutAway(o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    if (!(o->unkBA4 & 0x2000000)) {
        Char_DropHeldItems(o, 0);
    }
    if (o->act[1] != 7 && o->act[1] > 0 && o->act[2] == 0 && is_locally_controlled_actor_candidate(o) == 1) {
        func_34B7D0(0x26, 0, 0);
    }
    switch (o->act[1]) {
    case 0:
        tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate(o);
        break;
    case 1:
        initialize_and_tick_action_four_terminal_motion_1043_or_1044_candidate(o);
        break;
    case 2:
        enter_zero_health_action_four_and_publish_authority_event_zero_once_candidate(o);
        break;
    case 3:
        Char_StepDeathFall(o);
        break;
    case 4:
        enter_zero_health_stop_then_tick_animation_with_root_delta_cleared_candidate(o);
        break;
    case 5:
        hide_zero_health_actor_and_publish_authority_event_zero_for_action_four_variant_candidate(o);
        break;
    case 6:
        hide_zero_health_actor_and_publish_authority_event_zero_second_entry_candidate(o);
        break;
    case 7:
        hide_zero_health_actor_without_authority_event_zero_publication_candidate(o);
        break;
    case 8:
        hide_zero_health_actor_and_publish_authority_event_zero_third_entry_candidate(o);
        break;
    case 9:
        delegate_terminal_actor_motion_to_directional_response_with_reverse_yaw_vector_candidate(o);
        break;
    case 10:
        enter_zero_health_terminal_actor_and_request_authority_sound_zero_variant_candidate(o);
        break;
    case 11:
        enter_zero_health_terminal_actor_and_request_authority_sound_zero_second_variant_candidate(o);
        break;
    default:
        o->unk54F = 0;
        FIELD(o, s16, 0x548) &= ~1;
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

void func_005D2390(void) {
    switch (FIELD(D_0023AAD0, s8, 1)) {
    case 0:
        clear_float_overlay_state_and_status_candidate();
        cancel_profile_fade_and_clear_fullscreen_fade_candidate();
        initialize_cutscene_keyed_fullscreen_color_and_clear_track_pointer_candidate(0);
        start_letterbox_alpha_ramp_with_selected_direction_candidate(1, 1);
        func_1CFC50();
        FIELD(D_0023AAD0, s8, 1)++;
        break;
    case 1:
        func_005CFA30();
        FIELD(D_0023AAD0, s8, 1)++;
    case 2:
        if (func_005CFB00() != 0) {
            FIELD(D_0023AAD0, s8, 1)++;
            FIELD(D_0023AAD0, s8, 2) = 1;
        }
        break;
    case 3:
        if (--FIELD(D_0023AAD0, s8, 2) == 0) {
            FIELD(D_0023AAD0, s8, 1)++;
            FIELD(D_0023AAD0, s8, 2) = 1;
        }
        break;
    case 4:
        if (--FIELD(D_0023AAD0, s8, 2) == 0) {
            func_005D21E0();
            func_1BA7A0(0xA);
            FIELD(D_0023AAD0, s8, 2) = 0xA;
            FIELD(D_0023AAD0, s8, 1)++;
        }
        break;
    case 5:
        if (--FIELD(D_0023AAD0, s8, 2) == 0) {
            func_1C0940(2, 1);
            FIELD(D_0023AAD0, s8, 1)++;
        }
        func_005D2270();
        break;
    case 6:
        if (func_1C0C20() == 0) {
            FIELD(D_0023AAD0, s8, 1)++;
            func_1BA7A0(9);
            FIELD(D_0023AAD0, s8, 2) = 0xA;
        }
        func_005D2270();
        break;
    case 7:
        if (--FIELD(D_0023AAD0, s8, 2) == 0) {
            cancel_profile_fade_and_clear_fullscreen_fade_candidate();
            func_005D2240();
            FIELD(D_0023AAD0, s8, 2) = 0xA;
            FIELD(D_0023AAD0, s8, 1)++;
        } else {
            func_005D2270();
        }
        break;
    case 8:
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xF);
        break;
    }
}

void teardown_scenario_services_and_choose_runtime_mode_specific_callback_install_candidate(void) {
    clear_session_byte_3243CD();
    clear_float_overlay_state_and_status_candidate();
    cancel_profile_fade_and_clear_fullscreen_fade_candidate();
    initialize_cutscene_keyed_fullscreen_color_and_clear_track_pointer_candidate(0);
    start_letterbox_alpha_ramp_with_selected_direction_candidate(1, 1);
    func_005CD880();
    if (D_003065C2[0] == 1) {
        load_two_item_message_tables_then_scenario_map_at_aligned_buffer_tail_candidate();
        release_scene_caches_and_auxiliary_services_variant_candidate();
        replace_slot_four_with_external5ba1f0_then_request_modes_three_eight_candidate();
    } else {
        clr_shell_work();
        clr_item_work();
    }
}

void apply_pose_work_to_visible_transition_actor_sets_candidate(void) {
    s32 i;
    DrawObjFull *p;

    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p++) {
            if (p->active != 0 && p->visible != 0) {
                func_0064A530(p);
                Char_UpdateFace(p);
            }
        }
    }
    p = D_0023BE04;
    while (p != NULL) {
        if (p->active == 0 || p->visible == 0) {
            p = p->next;
        } else {
            func_0064A530(p);
            Char_UpdateFace(p);
            p = p->next;
        }
    }
}

/* Effect kind (its mask from D_006DE480) on matrix m at ofs (or 0), its 0xC set to counter. */
Obj250L *spawn_effect_by_id_palette_with_optional_vector_and_counter_candidate(s32 id, Mat44 *m, f32 *ofs, s32 counter) {
    f32 zero[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *p;

    if (ofs == NULL) {
        ofs = zero;
    }
    p = create_child_render_work_with_default_callback_tail_adapter_candidate(m, ofs, D_006DE480[id], id, 0, 0x1A193);
    if (p != NULL) {
        p->unkC = counter;
    }
    return p;
}

/* Makes effect kind of D_006D81E0 at ofs, on the owner's matrix when one is given; owned by the owner. */
Obj250L *allocate_actor_owned_surface_effect_from_mode_table_candidate(DrawObjFull *owner, s32 kind, f32 *ofs) {
    Obj250L *p;
    Mat44 *m;
    s32 id;
    void *update;

    id = D_006D81E0[kind * 2];
    m = NULL;
    update = D_006D81E4[kind * 2];
    if (owner != NULL) {
        m = (Mat44 *)((u8 *)owner + 0x50);
    }
    p = create_child_render_work_and_optional_parent_matrix_candidate(m, ofs, D_006DE480[id], id, 0, 0x1A193, update);
    if (p != NULL) {
        p->unk4 = kind;
        FIELD(p, f32, 0x88) = 0.0f;
        FIELD(p, f32, 0x84) = 0.0f;
        FIELD(p, f32, 0x80) = 0.0f;
        FIELD(p, f32, 0x8C) = 1.0f;
        p->unk23E = 0;
        p->owner = owner;
        func_005BA250(p);
    }
    return p;
}

s32 admit_cached_steering_target_inside_five_hundred_and_update_distance_band(DrawObjFull *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xCC2) == 1) {
        switch (FIELD(o, u8, 0xCC3)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            func_340560((f32 *)((u8 *)o + 0xCB0), (f32 *)((u8 *)o + 0xCA4), (f32 *)((u8 *)o + 0x38));
            d = flvecCalcLength((f32 *)((s32)o + 0xCB0));
            FIELD(o, s16, 0xCC0) = FIELD(o, s16, 0xCBE) - o->unk92;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                FIELD(o, u8, 0xCCA) = 0;
            } else {
                FIELD(o, u8, 0xCCA) = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

s32 admit_received_actor_command_by_opcode_distance_and_yaw_difference_candidate(DrawObjFull *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xCC2) == 1) {
        switch (FIELD(o, u8, 0xCC3)) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            func_340560((f32 *)((u8 *)o + 0xCB0), (f32 *)((u8 *)o + 0xCA4), (f32 *)((u8 *)o + 0x38));
            d = flvecCalcLength((f32 *)((s32)o + 0xCB0));
            FIELD(o, s16, 0xCC0) = FIELD(o, s16, 0xCBE) - o->unk92;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                FIELD(o, u8, 0xCCA) = 0;
            } else {
                FIELD(o, u8, 0xCCA) = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

s32 admit_actor_60bd20_received_command_by_state_distance_and_yaw_candidate(DrawObjFull *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xCC2) == 1) {
        switch (FIELD(o, u8, 0xCC3)) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            func_340560((f32 *)((u8 *)o + 0xCB0), (f32 *)((u8 *)o + 0xCA4), (f32 *)((u8 *)o + 0x38));
            d = flvecCalcLength((f32 *)((s32)o + 0xCB0));
            FIELD(o, s16, 0xCC0) = FIELD(o, s16, 0xCBE) - o->unk92;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                FIELD(o, u8, 0xCCA) = 0;
            } else {
                FIELD(o, u8, 0xCCA) = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

s32 prepare_variant_f_saved_transform_interpolation_if_near_candidate(DrawObjFull *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xCC2) == 1) {
        switch (FIELD(o, u8, 0xCC3)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_340560((f32 *)((u8 *)o + 0xCB0), (f32 *)((u8 *)o + 0xCA4), (f32 *)((u8 *)o + 0x38));
            d = flvecCalcLength((f32 *)((s32)o + 0xCB0));
            FIELD(o, s16, 0xCC0) = FIELD(o, s16, 0xCBE) - o->unk92;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                FIELD(o, u8, 0xCCA) = 0;
            } else {
                FIELD(o, u8, 0xCCA) = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

s32 admit_near_actor_contact_target_and_cache_delta_bearing_and_close_range_flag(DrawObjFull *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xBA3) == 0) {
        if (FIELD(o, u8, 0xCCB) == 0) {
            if (FIELD(o, u8, 0xCC2) == 1) {
                switch (FIELD(o, u8, 0xCC3)) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                    func_340560((f32 *)((u8 *)o + 0xCB0), (f32 *)((u8 *)o + 0xCA4), (f32 *)((u8 *)o + 0x38));
                    d = flvecCalcLength((f32 *)((s32)o + 0xCB0));
                    FIELD(o, s16, 0xCC0) = FIELD(o, s16, 0xCBE) - o->unk92;
                    if (d >= 500.0f) {
                        return 0;
                    }
                    if (d <= 200.0f) {
                        FIELD(o, u8, 0xCCA) = 0;
                    } else {
                        FIELD(o, u8, 0xCCA) = 1;
                    }
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}

/* match: the length call gets the vector through an integer address (`(s32)o + 0xCB0`); the same shape repeats in the six functions below and in the 61c3e0 one. */
s32 prepare_short_saved_transform_reentry_delta_candidate(DrawObjFull *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xCC2) == 1) {
        switch (FIELD(o, u8, 0xCC3)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            func_340560((f32 *)((u8 *)o + 0xCB0), (f32 *)((u8 *)o + 0xCA4), (f32 *)((u8 *)o + 0x38));
            d = flvecCalcLength((f32 *)((s32)o + 0xCB0));
            FIELD(o, s16, 0xCC0) = FIELD(o, s16, 0xCBE) - o->unk92;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                FIELD(o, u8, 0xCCA) = 0;
            } else {
                FIELD(o, u8, 0xCCA) = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

s32 prepare_actor_61c3e0_saved_snapshot_interpolation_when_distance_admitted_candidate(DrawObjFull *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xBA3) == 0) {
        if (FIELD(o, u8, 0xCCB) == 0) {
            if (FIELD(o, u8, 0xCC2) == 1) {
                switch (FIELD(o, u8, 0xCC3)) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 18:
                case 19:
                case 20:
                    func_340560((f32 *)((u8 *)o + 0xCB0), (f32 *)((u8 *)o + 0xCA4), (f32 *)((u8 *)o + 0x38));
                    d = flvecCalcLength((f32 *)((s32)o + 0xCB0));
                    FIELD(o, s16, 0xCC0) = FIELD(o, s16, 0xCBE) - o->unk92;
                    if (d <= 10.0f || d >= 500.0f) {
                        return 0;
                    }
                    if (d <= 200.0f) {
                        FIELD(o, u8, 0xCCA) = 0;
                    } else {
                        FIELD(o, u8, 0xCCA) = 1;
                    }
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}

s32 condition_compare_any_other_enabled_same_room_actor_distance_against_two_hundred_candidate(TalkCond *c, DrawObjFull *me) {
    DrawObjFull *p;
    s32 i;
    s32 found;
    f32 dx;
    f32 dz;
    f32 d;

    p = D_00476DD0;
    found = 0;
    for (i = 0; i < 8; i++, p++) {
        if ((p->active & p->visible) && p != me && me->unk1E2 == p->unk1E2) {
            dx = FIELD(p, f32, 0x38) - FIELD(me, f32, 0x38);
            dz = FIELD(p, f32, 0x40) - FIELD(me, f32, 0x40);
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 200.0f) {
                    found = 1;
                }
                break;
            case 1:
                if (!(d <= 200.0f)) {
                    found = 1;
                }
                break;
            case 2:
                if (d < 200.0f) {
                    found = 1;
                }
                break;
            case 3:
                if (!(d <= 200.0f)) {
                    found = 1;
                }
                break;
            case 4:
                if (d <= 200.0f) {
                    found = 1;
                }
                break;
            case 5:
                if (!(d < 200.0f)) {
                    found = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !found;
    }
    return found != 0;
}

s32 condition_compare_any_other_enabled_same_room_actor_distance_against_eight_hundred_candidate(TalkCond *c, DrawObjFull *me) {
    DrawObjFull *p;
    s32 i;
    s32 found;
    f32 dx;
    f32 dz;
    f32 d;

    p = D_00476DD0;
    found = 0;
    for (i = 0; i < 8; i++, p++) {
        if ((p->active & p->visible) && p != me && me->unk1E2 == p->unk1E2) {
            dx = FIELD(p, f32, 0x38) - FIELD(me, f32, 0x38);
            dz = FIELD(p, f32, 0x40) - FIELD(me, f32, 0x40);
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 800.0f) {
                    found = 1;
                }
                break;
            case 1:
                if (!(d <= 800.0f)) {
                    found = 1;
                }
                break;
            case 2:
                if (d < 800.0f) {
                    found = 1;
                }
                break;
            case 3:
                if (!(d <= 800.0f)) {
                    found = 1;
                }
                break;
            case 4:
                if (d <= 800.0f) {
                    found = 1;
                }
                break;
            case 5:
                if (!(d < 800.0f)) {
                    found = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !found;
    }
    return found != 0;
}

void func_005DB7E0(DrawObjFull *o) {
    ActorLerp *l = (ActorLerp *)o;

    FIELD(o, s16, 0x54A) = 5;
    FIELD(o, u8, 0xC82) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 4);
            activate_actor_animation_track_banks(o);
        } else {
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 3);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_3404F0((f32 *)((u8 *)o + 0x38), l->delta, (f32 *)((u8 *)o + 0x38));
        o->unk92 = o->unk92 + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->unkC = l->savedC;
            o->unkE = l->savedE;
        }
        break;
    }
}

void interpolate_actor_to_received_pose_over_twenty_updates_then_restore_saved_state_tuple(DrawObjFull *o) {
    ActorLerp *l = (ActorLerp *)o;

    FIELD(o, s16, 0x54A) = 5;
    FIELD(o, u8, 0xC82) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 9);
            activate_actor_animation_track_banks(o);
        } else {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_3404F0((f32 *)((u8 *)o + 0x38), l->delta, (f32 *)((u8 *)o + 0x38));
        o->unk92 = o->unk92 + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->unkC = l->savedC;
            o->unkE = l->savedE;
        }
        break;
    }
}

void tick_actor_61c3e0_primary_one_secondary_twenty_one_twenty_step_snapshot_restore_candidate(DrawObjFull *o) {
    ActorLerp *l = (ActorLerp *)o;

    FIELD(o, s16, 0x54A) = 5;
    FIELD(o, u8, 0xC82) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 7, 0.0f);
            activate_actor_animation_track_banks(o);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 6, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_3404F0((f32 *)((u8 *)o + 0x38), l->delta, (f32 *)((u8 *)o + 0x38));
        o->unk92 = o->unk92 + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->unkC = l->savedC;
            o->unkE = l->savedE;
        }
        break;
    }
}

void variant_f_twenty_update_saved_transform_interpolation_candidate(DrawObjFull *o) {
    ActorLerp *l = (ActorLerp *)o;

    FIELD(o, s16, 0x54A) = 5;
    FIELD(o, u8, 0xC82) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 2, 0.0f);
            activate_actor_animation_track_banks(o);
        } else {
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 1, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_3404F0((f32 *)((u8 *)o + 0x38), l->delta, (f32 *)((u8 *)o + 0x38));
        o->unk92 = o->unk92 + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->unkC = l->savedC;
            o->unkE = l->savedE;
        }
        break;
    }
}

void func_0059CEB0(DrawObjFull *o) {
    ActorLerp *l = (ActorLerp *)o;

    FIELD(o, s16, 0x54A) = 5;
    FIELD(o, u8, 0xC82) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 3, 0.0f);
            activate_actor_animation_track_banks(o);
        } else {
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 2, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_3404F0((f32 *)((u8 *)o + 0x38), l->delta, (f32 *)((u8 *)o + 0x38));
        o->unk92 = o->unk92 + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->unkC = l->savedC;
            o->unkE = l->savedE;
        }
        break;
    }
}

void interpolate_received_actor_transform_over_twenty_ticks_and_restore_command_state_candidate(DrawObjFull *o) {
    ActorLerp *l = (ActorLerp *)o;

    FIELD(o, s16, 0x54A) = 5;
    FIELD(o, u8, 0xC82) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 8, 0.0f);
            activate_actor_animation_track_banks(o);
        } else {
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 5, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_3404F0((f32 *)((u8 *)o + 0x38), l->delta, (f32 *)((u8 *)o + 0x38));
        o->unk92 = o->unk92 + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->unkC = l->savedC;
            o->unkE = l->savedE;
        }
        break;
    }
}

void sequence_actor_5fa_primary_three_motion_a_c_vertical_recoil_and_recovery_candidate(DrawObjFull *o) {
    FIELD(o, s32, 0x1D8) = D_0023AB5C[0];
    *(Quad4 *)((u8 *)o + 0xC70) = *D_006F4CA4[0]->src;
    *(Quad4 *)((u8 *)o + 0x1AC) = *(Quad4 *)((u8 *)o + 0xC70);
    *(Quad4 *)((u8 *)o + 0x1BC) = *(Quad4 *)((u8 *)o + 0x1AC);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 0xA);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
            request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 0xC);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 2:
        o->unk38[1] = o->unk38[1] - 4.0f;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (FIELD(o, s16, 0x544) < 0) {
                save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(o, 3, 6);
            } else {
                o->act[2]++;
                choose_actor_5fa_side_step_motion_by_two_bounded_lateral_surface_probes_candidate(o, 1);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->unk92 = o->unk92 + 0x7FFF + 1;
            FIELD(o, u8, 0xBA3) = 1;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005CC6A0(o, 5);
            activate_actor_animation_track_banks(o);
            save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(o, 1, 2);
        }
        break;
    }
}

void sequence_actor_5fa_primary_three_motion_b_c_faster_vertical_recoil_candidate(DrawObjFull *o) {
    FIELD(o, s32, 0x1D8) = D_0023AB5C[0];
    *(Quad4 *)((u8 *)o + 0xC70) = *D_006F4CA4[0]->src;
    *(Quad4 *)((u8 *)o + 0x1AC) = *(Quad4 *)((u8 *)o + 0xC70);
    *(Quad4 *)((u8 *)o + 0x1BC) = *(Quad4 *)((u8 *)o + 0x1AC);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 0xB);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
            request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 0xC);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 2:
        o->unk38[1] = o->unk38[1] - 8.0f;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (FIELD(o, s16, 0x544) < 0) {
                save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(o, 3, 6);
            } else {
                o->act[2]++;
                choose_actor_5fa_side_step_motion_by_two_bounded_lateral_surface_probes_candidate(o, 1);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->unk92 = o->unk92 + 0x7FFF + 1;
            FIELD(o, u8, 0xBA3) = 1;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005CC6A0(o, 5);
            activate_actor_animation_track_banks(o);
            save_actor_5fa_state_install_explicit_primary_secondary_and_reset_timing_candidate(o, 1, 2);
        }
        break;
    }
}

void refresh_current_room_object_scene_program_from_flag_channel_four(u8 room, s32 chan) {
    u16 w;

    if ((u8)chan < 0x10) {
        w = D_0048AFB8[room][0];
        if (w & (1 << (u8)chan)) {
            if (room == D_003065AC[0]) {
                D_004747CB[(u8)chan * 0x60] = 0;
                choose_scene_program_1d_plus_descriptor_and_resource_mode_candidate(chan);
            }
        } else if (room == D_003065AC[0]) {
            D_004747CB[(u8)chan * 0x60] = 0;
            choose_scene_program_c_plus_descriptor_and_resource_mode_candidate(chan);
        }
    }
}

void close_selected_task_resource_and_clear_actor_session_state_candidate_00572BF0(u8 *job) {
    s32 id = FIELD(job, s32, 0x6C);

    if (id != 0xFF) {
        if (D_003AEF55[0] == id) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]][0] = 0;
        }
    }
    publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 0);
    PlayerFlag_Put(FIELD(job, s32, 0x60), 0, FIELD(job, u8, 0x100));
    Job_Clear(job);
}

/* match: the job word is read index first (`i * 4 + (s32)job + 0x60`) to get the original's address order. */
void emit_up_to_five_table_selected_yaw_pair_effects_candidate(u8 *job) {
    s32 i;
    s32 id;
    s32 k;

    for (i = 0; i < 5; i++) {
        id = *(s32 *)(i * 4 + (s32)job + 0x60);
        if (id != 0) {
            k = id - 1;
            spawn_yaw_pair_and_surface_adjusted_effect3e_candidate(D_006D5E00[k], D_006D5E40[k], D_006D5E50[k]);
        }
    }
    Job_Clear(job);
}
