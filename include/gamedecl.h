#ifndef GAMEDECL_H
#define GAMEDECL_H

/* Outside data and functions that several of GAME.BIN's files use, declared once. The files that declare one of
   these differently keep their own declaration (the difference is in the bytes they compile to). */

#include "common.h"

/* Data, by address. */
extern f32 D_00239CA8;   /* 0.001 */
extern f32 D_00239CD0;   /* 0.1 */
extern f32 D_00239D30;   /* 2 pi */
extern f32 D_00239E18;   /* 2 pi */
extern f32 D_00239E88;   /* how close to the axis counts as on it */
extern u8 D_0023A8F0[];   /* per door type: its first message */
extern s32 D_0023AE88;
extern s16 D_0023BB94;
extern s16 D_0023BB98;
extern s16 D_0023BD78;   /* (pools.c) a queue's read and write positions */
extern s16 D_0023BD7C;
extern s16 D_0023BD88;   /* how many */
extern s16 D_0023BD94;   /* how many */
extern s16 D_0023BDA4;   /* shots free */
extern s16 D_0023BDB0;   /* how many */
extern s16 D_0023BDBC;   /* effect parts free */
extern s16 D_0023BDC0;   /* free */
extern s16 D_0023BDCC[2];   /* objects in each list */
extern s16 D_0023BDEC;   /* free */
extern s16 D_0023BDFC;   /* free */
extern s16 D_0023BE08;
extern s32 D_0023BEC4;   /* the objects' triangles in use */
extern s32 D_0023BED8;   /* nodes */
extern s8 D_0023BF48;   /* (the objects' grid has floors) */
extern s8 D_0023BF4C;   /* objects placed */
extern s8 D_0023BF54;   /* objects placed */
extern s32 D_0023BF5C;
extern u8 *D_0023BFBC;
extern u8 *D_0023BFC4;   /* the room's */
extern u8 D_002F88B0[0x30];   /* how the game was started (title.c) */
extern u8 D_002F88D0[];
extern s8 D_003062BD[];   /* the set in use (-1: none) */
extern f32 D_00306338[3];   /* the camera */
extern u8 D_30659C[];
extern u16 D_003065AA[];   /* the scenario */
extern u8 D_00341EB0[];   /* the things' draw function */
extern u8 D_0036397C[];
extern u8 D_00389740[0x10];
extern s32 D_003AEF6C[];
extern u8 D_00476DC5[];   /* per player */
extern s32 D_0048AE9C[];
extern u8 D_0048AEA0[];
extern u8 D_0048AEA9[];   /* (in D_0048AC10) how many of ids are set */
extern u8 D_0048AEB0[];
extern u16 D_0048AFB0[][6];   /* per room: [0] open, [1] seen, [2] locked, [3] ..., [5] ... */
extern u32 D_0048BBC0[];
extern u8 D_0048BBE0[];   /* per event flag: who set it + 1 */
extern s8 D_0048BF50[];
extern u8 D_0048BF7D[];   /* our player number */
extern u8 D_0048BF7E[];
extern u8 D_0048BF93[];   /* counts frames */
extern u8 D_0048C01A[];   /* the difficulty */
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern u8 D_004BBA40[];
extern u8 D_006DE480[];   /* per effect: its mask */
extern u32 D_006E6C70[];   /* per character: the virus count that is 100% */
extern f32 D_006E6CB0[][3];   /* per character: its size */
extern s32 D_0070E6D0[];   /* the objects' triangles (collgrid.c) */
extern u8 D_0070F8B0[0x848];   /* (the map marks) */
extern s8 D_00716510[600];
extern u32 D_00719628[];   /* the timers running (a bit each) */
extern u8 D_0071A005[];
extern s16 D_0071A006[];
extern u8 D_0071A074[];
extern u8 D_0071A075[];

/* Functions, by address. */
s32 read_requested_disc_file_bytes_using_uppercase_prefixed_path(const char *name, void *buf, s32 size);
f32 turn65536_units_to_radians_single_wrap(u32 a);
f32 atan2_float_tail_adapter_candidate(f32 y, f32 x);
f32 cosine_vu0_tail_adapter_candidate(f32 x);
void find_and_clear_animation_track_links(void *anim, u16 layer);
void tail_alias_texture_palette_residency_list_admission_candidate(s32 n, u32 *tex);
s32 load_current_scenario_member_by_name(const char *name, void *buf);
void stop_three_stream_channels_in_status_three_candidate(void);
void prepare_stream_channel_afs_start_with_armed_start_wait_candidate(s32 n, s32 byId, s32 file, s32 ptid);
u16 func_001ADEF0(s32 n);
void publish_combined_render_mode_from_two_lookup_tables(s32 a, s32 b);
void route_session_operation_to_overlay_entry_810AC0_or_812B80(void);
s32 func_001AF0A0(void);
void route_session_operation_with_two_zero_arguments(u8 player);
void request_room_owner_by_session_mode_candidate(u8 player);
s32 test_first_room_owner_by_session_mode_candidate(u8 player);
void enqueue_callback_work_by_camera_distance_candidate(void *fn, void *a, void *b);
void select_font_six_then_reset_text_render_workspace_and_register_draw_callback(void);
void clear_resident_text_queue_work_only_candidate(void);
s32 return_disabled_resident_feature_query_zero_candidate(s32 flag);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);
void stop_port_zero_controller_vibration_candidate(void);
void request_port_zero_vibration_pattern_with_saved_option_gate_candidate(s32 arg);
s32 start_float_overlay_fall_with_session_shifted_duration_candidate(s16 frames, u32 color);
void initialize_cutscene_keyed_fullscreen_color_and_clear_track_pointer_candidate(u32 color);
void func_001BA180(void);
void func_001BA7A0(s32 a);
void release_first_matching_asset_for_each_key_in_range_candidate(s32 first, s32 n);
void load_single_mode_navigation_resource_and_initialize_owned_overlay_consumers_candidate(void);
void load_scenario_dm_event_file_into_selected_workspace_candidate(s32 mode);
void decode_nested_npc_set_file_into_at_most_sixty_four_spawn_records_candidate(void);
void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
void func_003405D0(f32 *out, const f32 *v, f32 s);
void func_00340FC0(f32 s, const f32 *dir, const f32 *p, f32 *out);
f32 func_00341860(f32 x);   /* square root */
void func_00341B20(void);
void func_00341B50(void);
void func_00345480(void);
void func_00345740(void);
void func_00346810(void);
void func_00346900(void);
void func_00346990(void);
void func_003478F0(void);
void func_0034B7D0(s32 a, s32 b, s32 c);
void FlagWord_SetTold(s32 row, s32 bit, s32 col);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
s32 Map_IsLevelShown(s32 n);
void decrement_room_object_counter_with_flag_gates_and_reload_scene_program_on_expiry(u8 room, u8 bit, s32 value);
s32 func_005436F0(void *t);
void func_005437C0(void);
void *create_callback_task(void *owner, void *fn);
void run_four_active_large_callbacks(void);
void constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate(f32 *to, f32 *from, f32 *out);
void func_00560880(void);
void func_00566D90(void);
void ItemSlot_ClearAllReservations(void);
void ItemSlot_PutAway(u8 slot);
void ItemSlot_UseUp(u8 slot);
s8 func_00584800(u8 item);
void Job_Unhook(s32 i);
void tick_camera_override_modes_effect_tasks_duration_and_view_publication_candidate(void);
void RoomCam_Choose(void);
void MsgCam_UpdateKeys(void);
void apply_model_style_override_and_advance_interaction_records_candidate(void);
void service_linked_contact_packets_dispatch_four_shapes_and_route_contact_events_candidate(void);
void spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(f32 *pos, s16 *wait);
void tick_scene_countdown_and_clear_completion_word(void);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void GameState_Playing(void);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);
s32 query_swept_sphere_grid_and_collect_contacts_candidate(f32 r, f32 *from, f32 *to, f32 *n, f32 *push, f32 *q, u32 mask, u32 mask2, s32 thing);
void func_005E8600(void);
void reset_runtime_route_point_records_and_count_candidate(void);   /* (pools.c) clears the nodes */
void publish_forced_selected_actor_terminal_state_with_optional_partial_state_restore(s32 a);
void Players_Update(void);
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void);
void register_unique_room_entity_kind_and_id_in_first_free_slot(u8 type, s16 id);
void service_room_entity_owner_changes_and_flush_queued_payloads(void);
void reset_room_entity_payload_and_owner_change_queue_counts(void);
void invalidate_registry_owner_for_selected_session_member(u8 player);
void func_00651340(void);
void func_00651660(void);
s32 Npc_PlaceModel(s32 model, s32 x, s32 y, s32 z);
void Script_SkipFalseIf(void);
void RoomObj_LoadPlacements(void);
void RoomObj_BuildGrid(void);
void RoomObj_BuildBlockedGrid(void);
void RoomObj_MoveChar(s8 now, s8 prev);
s8 RoomObj_AtCell(s8 x, s8 z);
f32 RoomObj_GetLift(u8 area);
void RoomLight_SetCurrent(u8 kind);
void commit_admitted_scene_program_terminal_first_segment_matrix_candidate(u8 n);
void Talk_Update(void);
void set_or_clear_auxiliary_spk_bit_from_boolean_argument_candidate(s32 n, s32 on);
void func_00687E90(void);
void load_scenario_emd_records_and_expand_selected_spawn_group_candidate(void);
void instantiate_current_room_and_admitted_remote_emd_actor_nodes_and_sound_set_candidate(void);
void func_006897A0(void);
void rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate(void);
void set_item_message_cache_control_word_when_allocated_candidate(s32 a);
void load_scenario_door_records_and_initialize_admission_bytes_candidate(void);
void func_006AB4E0(s32 a);
s32 func_006AC490(void);
void gameplay_ui_update_dispatch(void);
void start_or_extend_actor_stat_notification_candidate(void);
void func_006AE420(s32 mode, u8 player);
void AdxDelete__Fv(void);
void CpSnd_pause_on(void);
void Mtx_Mul(f32 *out, const f32 *a, const f32 *b);
s32 file_size_query(const char *name);
f32 flAbs(f32 x);
void flCompact(void);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
f32 flGetMotionSetTime(s32 motion);
void flSndAllStop(void);
void flmatInvert(f32 *out, const f32 *m);
void flmatMul33(f32 *out, const f32 *a, const f32 *b);
void flmatSetTrans(f32 x, f32 y, f32 z, f32 *m);
void flvecApplyMat33_2(f32 *v, const f32 *m);
f32 flvecCalcDistance(const f32 *a, const f32 *b);
f32 flvecCalcLength(const f32 *v);
void flvecCopy(f32 *dst, const f32 *src);
f32 flvecInnerProduct(const f32 *a, const f32 *b);
void flvecOuterProduct(f32 *out, const f32 *a, const f32 *b);
void flvecRotY(f32 *v, f32 angle);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 is_idle(void);
void load_asset_with_callback(void);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
s32 rescache_lookup_current(s32 id);

#endif
