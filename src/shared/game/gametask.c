// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN: the game's main task (slot 4) and its top-level states. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

/* After the event: the pools are reset and each character gets its player's id (offline, all of
   them get ours); Options.unk1E is the table entry for our id. */

typedef struct {
    u8 unk0[0x280];
    u8 players[4][3];   /* 0x280: (byte 1) the player's id */
} ScenePlayers;

/* A 2D sprite (12 bytes): its picture (D_006D8F80), or (kind not 0) a plain box. */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Sprite2;

typedef struct {
    s32 tex;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
} SpritePicW;          /* a picture: its texture (in D_0023BEA4's table) and where in it */

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;

/* The loaded messages' scene table (0x10 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 scene;          /* 0x04 */
    u8 unk6[6];
    u8 kind;            /* 0x0C */
    u8 unkD[3];
} MsgScene;

/* Per scene, two lists of moves (0x38 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x38 - 4];
} MsgMove;

/* Per set, 7 lists of moves (0x24 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x24 - 4];
} MsgSetMove;

/* One of a message's 16 things (0x11A0 bytes). */
typedef struct {
    s8 on;              /* 0x00 */
    s8 shown;           /* 0x01 */
    u8 type;            /* 0x02: 10 */
    u8 unk3[0x18 - 3];
    s16 rot[3];         /* 0x18 */
    u8 unk1E[2];
    s32 x;              /* 0x20: (floats, copied as words) */
    s32 y;              /* 0x24 */
    f32 z;              /* 0x28 */
    u8 unk2C[0x1178 - 0x2C];
    void *placed;       /* 0x1178: the move that placed it */
    s32 unk117C;        /* 0x117C */
    u16 id;             /* 0x1180 */
    u8 unk1182[0x118C - 0x1182];
    s32 flags;          /* 0x118C: 1 unk117C set, 2 placed */
    u8 unk1190[0x11A0 - 0x1190];
} MsgThing;

/* A thing's move (0x24 bytes, like MsgSetMove). */
typedef struct {
    u8 unk0;
    u8 op;              /* 0x01: 0 place, 1 show/hide, 2 unk117C, 3 attach */
    u16 time;           /* 0x02 */
    s32 a;              /* 0x04 */
    s32 b;              /* 0x08 */
    f32 z;              /* 0x0C */
    s16 ang[3];         /* 0x10: degrees */
    u8 unk16[0x20 - 0x16];
    s32 who;            /* 0x20: (3) a thing (b != 0) or a set */
} MsgThingMove;

/* A message's effects (0x24 bytes an entry, MsgWork.unk2E of them; 0xFFFF time once done). */
typedef struct {
    f32 x, y, z;
} MsgFxPos;

typedef struct {
    s16 x, y, z, w;
} MsgFxRot;

typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u16 id;             /* 0x04: 0x8000: a sound (unk6) */
    s16 unk6;           /* 0x06 */
    MsgFxPos pos;       /* 0x08 */
    MsgFxRot rot;       /* 0x14 */
    u8 unk1C[4];
    s16 n;              /* 0x20: 1: on nothing */
    s16 unk22;          /* 0x22 */
} MsgEffect;

/* Per light (MsgWork.unk1C of them), two lists of changes (0x30 bytes an entry). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x30 - 4];
} MsgLightMove;

/* A message's camera cuts (0x10 bytes an entry, MsgWork.unk20 of them). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u16 id;             /* 0x04 */
    u8 flag;            /* 0x06 */
    u8 unk7;
    f32 a;              /* 0x08 */
    f32 b;              /* 0x0C */
} MsgCut;

/* A message's scene effects (0x28 bytes an entry, MsgWork.unk22 of them). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 kind;            /* 0x04 */
    u8 unk5[0x28 - 5];
} MsgSceneFx;

typedef struct {
    u16 id;
    u8 unk2[10];
} Entry358F00;

/* D_0023BEA4's work as func_005D2170 reads it. */
typedef struct {
    u8 unk0[0x31C];
    u16 unk31C;         /* 0x31C: counts 0 to 0x1F, a step per sprite drawn */
    u8 unk31E[0x525 - 0x31E];
    u8 unk525;          /* 0x525: a bit per entry */
    s8 unk526;          /* 0x526: how many entries count */
    u8 unk527[0x530 - 0x527];
    s32 unk530[3];      /* 0x530: per entry (2: does not count) */
} Work23BEA4;

/* What func_005D1D50 draws a picture at. */
typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 w;
    s16 h;
} SpriteAt;

/* An entry of the pool D_00360104 as claim_temporary_scene_object_record reads it. */
typedef struct {
    s8 active;          /* 0x0 */
    s8 unk1;
    u8 type;            /* 0x2 */
    u8 unk3[0x1198 - 0x3];
    s32 unk1198;        /* 0x1198: taken */
    s32 unk119C;
} Pool11A0;

extern u8 D_00306659[];         /* (Options) how the title is entered next */
extern s8 D_0023BE28, D_0023BE29, D_0023BE30, D_0023BE31;
extern u8 D_0047F4D0[0xA340];
extern u8 D_003F3090[0xCC10];
extern u8 D_0042A2C0[0x3FC50];
extern u8 D_00469F10[0x6180];
extern u8 D_00389750[0xA048];
#ifdef VERSION_F2
extern u8 D_0039A3D0[0x15A70];
#else
extern u8 D_0039A3D0[0x129B0];
#endif
extern u8 D_004BDA30[0x60];
extern u8 D_004BD990[0xA0];
#ifdef VERSION_F2
extern u8 D_00470090[0x7550];
#else
extern u8 D_00470090[0x6D40];
#endif
extern u8 D_003BB520[0x2090];
extern u8 D_003B9490[0x2090];
extern u8 D_0070E4D0[0x14];
extern s8 *D_006D8EB0[];
extern s32 D_0023BE98;
extern u32 D_0023BE14;          /* players */
extern u32 D_003064D0[];        /* buttons pressed this frame (unsized: not $gp-relative) */
extern ScenePlayers D_0048AC10;
extern DrawObjFull D_00476DD0[];
extern u8 D_00825400[][3];      /* (online) the players: character, ... */
extern char *D_006DA350[];      /* room 1's music by our character: without Kevin */
extern char *D_006DA370[];      /* ... with Kevin */
extern char D_0070AEA0[];
extern char D_0070AEC0[];
extern char D_0070AEE0[];
extern SpritePicW D_006D8F80[];
extern u32 *D_0023BEA4;

/* The characters' player ids (offline, from the tables at D_006D8630) and the room's data. */
extern u8 *D_006D8630[];

extern s8 D_0048BF88[];
extern u8 D_0035FFFB[];         /* (the next room's) */
extern u8 D_0035FFFF[];
extern s32 D_003AEF70[];
extern MsgWork *D_0023BE7C;     /* the message (D_0035FFD0) */
extern void (*D_006D8A70[16])(void);
extern MsgScene *D_0023BD60;
extern MsgMove *D_003613B0[][2];
extern MsgSetMove *D_00360E80[16][8];
extern MsgThingMove *D_00360AE0[16][7];
extern MsgEffect *D_0023BD70;
extern MsgLightMove *D_003612A0[][2];
extern MsgCut *D_0023BE8C;
extern MsgSceneFx *D_0023BD64;
extern DrawObjFull *D_00360100[];       /* the players' pool */
extern s8 D_0023BE80;                   /* how many bytes D_0070E4F0 holds */
extern s8 D_0070E4F0[];
extern s8 D_0023BE84;                   /* how many bytes D_0070E510 holds */
extern s8 D_0070E510[];
extern Entry358F00 D_00358F00[];        /* ends with id 999 */
extern char D_0070AC40[];
extern SpriteQuad D_006D8F60;
extern u8 D_006D9A78[];
extern Sprite2 D_006D9A60[];
extern SpritePicW D_006D98F0[];
extern Pool11A0 *D_00360104[];
extern char D_0070A7A0[];

void clear_two_scene_state_blocks(void);
void route_session_operation_to_overlay_entry_8101D0_or_811BB0(s32 a);
void initialize_model_part_record_arena_candidate(s32 count);
void set_resident_callback_slot_cleanup_function_candidate(s16 slot, void (*onKill)(void));
void clear_float_overlay_state_and_status_candidate(void);
void func_005CD880(void);
void initialize_seven_hundred_model_pointer_cache_slots_to_minus_one(void);
void initialize_sixty_four_motion_token_cache_slots_to_minus_one(void);
void func_001B0230(void);
void func_001B02B0(void);
void zero_global_motion_resource_stores_and_reset_id_map_candidate(void);
void func_001B1360(void);
void func_001B13D0(void);
void set_rgb_palette_entry_and_publish_opaque_color(s32 i);
void initialize_cached_render_mode_and_default_parameters(s32 i);
void clear_room_owned_entity_registry_and_pending_message_buffers(void);
void clear_all_eight_primary_actor_slots_8700_bytes_candidate(void);
void func_00651040(void);
void func_00551DB0(void);
void func_005A9740(void);
void func_00590B60(void);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void func_006AC300(void);
void func_006200C0(void);
void func_00543580(void);
void cleanup_callback_banks_by_session_state_and_run_saved_phase_callbacks_candidate(void);
void clear_four_large_callback_records(void);
void func_0067ED70(void);
void func_00543D00(void);
void func_0067B520(void);
void func_006631B0(void);
void clear_single_room_navigation_banks(void);
void clear_sixty_four_auxiliary_actor_persistent_descriptors(void);
void func_00651E10(s32 a);
void clear_cutscene_transition_tables_and_counts_candidate(void);
void clear_all_four_room_sound_work_records_candidate(void);
void route_enabled_session_operation_to_810200_or_811DE0(void);
void route_enabled_session_operation_to_810840_or_812920(void);
void advance_queued_text_lifetimes_fades_and_gameplay_ui_gate_candidate(void);
void teardown_scenario_services_and_choose_runtime_mode_specific_callback_install_candidate(void);
void sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate(void);
void load_scenario_stage_resources_then_enter_active_primary_two_candidate(void);
void func_005CDA50(void);
void sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CE080(void);
void sequence_six_phase_scenario_shutdown_restore_and_actor_reload_candidate(void);
void finish_scenario_primary_five_cleanup_and_request_primary_seven_candidate(void);
void request_scenario_exit_primary_c_when_control_byte_f9_set_candidate(void);
void func_005CE900(void);
void func_005CECA0(void);
void func_005D25D0(void);
void func_005D2A90(void);
static s8 *find_route_graph_node_list_by_signed_id_candidate(s8 from, s8 *tbl);
s8 func_005CCF30(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps);
void func_001B69A0();
void set_session_byte_3243CD(void);
void reset_pools_initialize_roster_and_session_actor_flags_candidate(void);
void prepare_current_scenario_resource_subsystems_candidate(void);
void func_005BA9D0(void);
void func_0034E9E0(void);
void start_owned_e3_mix_adx_on_channel_zero_candidate(s32 a);
s32 query_prepared_stream_channel_start_readiness_candidate(s32 a);
void func_00349D00(void);
s32 func_0034A290(void);
s32 func_0034A2F0(void);
void conditionally_release_stream_start_wait_candidate(s32 a);
void func_00349E20(void);
void Script_RunRoomStart(void);
void func_005D2920(s16 a);
void Msg_ShowNext();           /* (s16, unused: one call passes nothing) */
void Msg_Finish(void);
void func_00349B40(void);
void func_005BDC80(void);
s32 get_session_mode_byte(void);
void route_registry_member_state_type_one_notice(s32 a);
void cancel_profile_fade_and_clear_fullscreen_fade_candidate(void);
void refresh_room_selection_and_four_actor_room_ids_candidate(void);
int flSetRenderState(int state, u32 value);
void emit_textured_sprite_from_signed_halfword_descriptor_candidate(SpriteQuad *q);
void net_flps0004(SpriteBox *b);

/* After an event: everything in the room is set up again (the characters, the scenario's
   tables, the script's routine 1, the enemies...). */
void read_shared_vblank_counter_without_advancing_game_state(void);

void load_voice_archive_slot_and_publish_loaded_identifier_byte_candidate(s32 player, u8 kind);
void initialize_scene_stream_stage_once_using_flag43fe_candidate(void);
void compact_resource_heap_around_two_resource_setup_stages_candidate(void);
void func_005BA810(void);
void load_actor_selected_weapon_sound_bank_synchronously_candidate(DrawObjFull *obj);
void load_actor_character_voice_bank_into_slot_four_plus_actor_candidate(DrawObjFull *obj);
void func_001AFBB0(void);
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void);
void initialize_scenario_resource_records_tables_and_actor_grants_candidate(void);
void func_0067B2C0(void);
void Script_RunRoomRoutine1(void);
void cache_ten_localized_resource_strings_in_bounded_slots_candidate(void);
void load_scenario_message_binary_with_optional_u_variant_candidate(void);
void load_current_scenario_rtp_file_into_shared_route_buffer_candidate(void);
void load_scenario_enemy_placement_epp_or_write_minus_one_marker_candidate(void);
void func_001D5200(void);
void clear_sixty_four_position_record_pool_candidate(void);
void func_0060DE80(void);
void draw_status_sprite_three_passes_after_frame_drain_candidate(void);
void load_current_selection_texture_list_at_key_2000_candidate(void);
void load_default_texture_list_at_key_2500_candidate(void);
s32 is_session_submode_1_or_2(void);
s32 func_00347340(DrawObjFull *obj, s32 a, u8 kind);
void func_00347580(DrawObjFull *obj, u8 kind);
void load_common_player_motion_once_and_reset_pair_cursors_candidate(void);
void load_scenario_numbered_motion_table_into_sparse_bank_candidate(u8 room);
void libsnap_send_op04_create_slot(void);
void queue_stream_request_2a00_if_online(u16 room);
void construct_scenario_object_bank_under_texture_key_2a00_candidate(u8 room);
void reset_active_actor_progression_and_temporary_modifiers_from_runtime_category_table_candidate(DrawObjFull *obj);

/* Entering a room: its data, then everything in it. */
void close_pending_sound_bank_loader_and_reset_queue_context_candidate(void);

void Script_StartIdleThreads(void);
void ensure_room_resources_for_cache_key(u8 room, u8 a, u8 b);
void refresh_selected_spk_and_spm_actor_and_common_resource_tables_candidate(void);
void ensure_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj);
void reload_common_and_character_motion_banks_when_room_selector_changes(void);
void func_001B1E70(void);
void reconcile_mode_one_asset_caches_against_two_requested_room_lists_candidate(void);
void broadcast_state2_members(void);
void instantiate_enabled_auxiliary_actor_descriptors_for_room_policy(void);
void clear_contact_registry_and_auxiliary_collision_boundary_candidate(void);
void load_relocate_and_dispatch_room_sections_through_owned_callback_table_candidate(void);
void apply_pending_actor_bound_scene_transition_control_candidate(void);
void Players_RoomStart(void);
void ItemObj_RemakeRoom(void);
void RoomObj_SetUpRoom(void);
void initialize_scene_texture_color_and_render_program_workers_candidate(void);
void initialize_four_room_sound_records_and_enqueue_room_cue_candidate(void);
void invoke_overlay_810F40_only_in_session_mode1(void);
#ifdef VERSION_F2
void admit_map_room_and_mark_its_door_record_groups_candidate(u16 room);
#else
void admit_map_room_and_mark_its_door_record_groups_candidate(u16 a);
#endif
void request_room_sound_final_variants_then_clear_work_pool_candidate(void);
void configure_stream_channel_level_ramp_candidate(s32 n, s32 a, s32 b);
s32 start_float_overlay_rise_with_session_shifted_duration_candidate(s16 frames, u32 color);
void service_deferred_actor_interaction_room_flag_clears_candidate(void);
s32 test_float_overlay_status_equals_63_candidate(void);
void pause_ADXT_channel_and_set_engine_pause_flag_candidate(s32 n);
void stop_stream_channel_and_clear_engine_flag_candidate(s32 n);
void service_scenario_gameplay_workers_with_signed_control_flag_and_late_phase_gate_candidate(void);
void func_00348DA0(void);
void collect_roster_for_cutscene_and_begin_scene_transition_candidate(void);
s32 func_005BDA70(void);
void update_active_transition_actors_in_fixed_and_linked_sets_candidate(u8 a);
void func_0064A6E0(void);
void apply_376cf0_to_eight_active_transition_actor_records_candidate(void);
void apply_pose_work_to_visible_transition_actor_sets_candidate(void);
void service_active_category_ten_model_records_in_fixed_sixteen_slot_bank(void);
void func_005BCBF0(void);
void release_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj);
void release_motion_family_zero_and_clear_global_flag_candidate(void);
void clear_text_queue_and_unregister_message_draw_callback_candidate(void);
void func_003419C0(void);
void Enemy_SaveRoomToSets(void);
void func_00652360(void);
void release_two_scene_models_and_resource_range_candidate(void);
void release_ten_secondary_actor_models_and_select_resource_range_candidate(s32 keep);
void release_linked_scene_models_and_select_primary_resource_range_candidate(s32 keep);
void clear_motion_and_scene_resource_selectors_and_reset_id_arrays(void);
void trim_inactive_model_part_arena_tail_after_highest_marked_span(void);
void reload_current_room_resources_and_publish_room_group_under_loading_gate_candidate(void);
s32 func_005BC430(void);
void func_005BC690(void);
void initialize_temporary_scene_actor_storage_candidate(void);
void start_letterbox_alpha_ramp_with_selected_direction_candidate(s32 a, s32 b);
s32 func_005BCD80(void);
void func_005903A0(void);
void clear_thirty_two_cutscene_light_start_end_record_pairs(void);
void clear_camera_curve_channel_state_108_bytes_candidate(void);
void func_0064A670(void);
void release_special_mode_scene_models_and_reset_three_ids_candidate(void);
void func_005BF950(void);
void load_model_motion_pair(void);
void load_demo_motion_triple(s32 room, s32 a, s32 b, s32 who);
void load_indexed_cutscene_texture_list_at_key_3000_plus_eight_index_candidate(u8 i, u16 id);
void send_op0b_small(void *t, u8 i, u16 id);
void load_demo_bg_motion(s32 room, s32 a, s32 b, s32 who);
void func_0064A6F0(s32 id, s32 a, s32 x, s32 y);
void load_current_selection_texture_list_at_key_2400_candidate(void);
void build_and_send_list_screen_msg(void);
void func_005BC7D0(void);
void prepare_current_scene_adx_stream_from_scenario_name_table_candidate(void);
void select_scene_list_adx_entries_and_restart_stream_candidate(void);
s32 func_005C0C60(void);
void func_00349DE0(void);
void restore_channel_current_level_clear_pause_flag_and_unpause_candidate(s32 n);
void stop_stream_channel_after_backend_noop_candidate(s32 n);
void func_005C0E10(void);
void interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate(s8 i);
void MsgCam_UpdateCut(void);
void func_005903E0(MsgMove *m);
void func_005BDD10(void);
void apply_seven_cutscene_actor_command_kinds_candidate(s32 id, MsgSetMove *m);
void consume_seven_cutscene_entity_streams_at_exact_frame_candidate(void);
void derive_attachment_pose_from_normalized_parent_node_basis_scaled_offset_and_local_rotation(MsgThing *t, s32 to, MsgThingMove *m, s32 n);
void consume_seven_cutscene_model_object_command_streams_candidate(void);
void func_005479C0(s32 n);
s32 get_scene_entity_model_node_candidate(s32 a, s32 n, s32 c);
void instantiate_table_driven_render_effect_or_delayed_effect_spawner(s32 id, s32 on, f32 *pos, s16 *rot);
void bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate(MsgLightMove *m, s8 i);
void *func_005C0C00(s32 id);
void install_camera_chunk_channels(void *p, s32 flag, f32 a, f32 b);
void optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(s16 *m);
void rescache_alloc_load_variantA(s32 id, void *buf);
void initialize_render_state_if_flag_clear_candidate(void);
void func_005D1D50(void *pic, SpriteAt *at, s32 n, u32 color, s32 a);
void bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree(u8 *j);
void func_001CFC50(void);

/* Clears the game's data and every subsystem. */
void func_005BA390(void) {
    D_0023BE31 = 0;
    D_0023BE30 = 0;
    D_0023BE29 = 0;
    D_0023BE28 = 0;
    memset(D_0047F4D0, 0, sizeof(D_0047F4D0));
    memset(D_003F3090, 0, sizeof(D_003F3090));
    memset(D_0042A2C0, 0, sizeof(D_0042A2C0));
    memset(D_00469F10, 0, sizeof(D_00469F10));
    memset(D_00389750, 0, sizeof(D_00389750));
    memset(D_0039A3D0, 0, sizeof(D_0039A3D0));
    memset(D_004BDA30, 0, sizeof(D_004BDA30));
    memset(D_004BD990, 0, sizeof(D_004BD990));
    memset(D_00470090, 0, sizeof(D_00470090));
    memset(D_003BB520, 0, sizeof(D_003BB520));
    memset(D_003B9490, 0, sizeof(D_003B9490));
    clear_all_eight_primary_actor_slots_8700_bytes_candidate();
    func_00651040();
    func_00687E90();
    func_00560880();
    func_00551DB0();
    func_005A9740();
    func_00590B60();
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    func_006AC300();
    func_006200C0();
    func_00543580();
    cleanup_callback_banks_by_session_state_and_run_saved_phase_callbacks_candidate();
    clear_four_large_callback_records();
    func_0067ED70();
    reset_runtime_route_point_records_and_count_candidate();
    func_00543D00();
    func_0067B520();
    func_006631B0();
    if (is_idle() == 1) {
        clear_single_room_navigation_banks();
    }
    clear_sixty_four_auxiliary_actor_persistent_descriptors();
    func_00651E10(0xFF);
    memset(D_0070E4D0, 0xFF, sizeof(D_0070E4D0));
    clear_cutscene_transition_tables_and_counts_candidate();
    clear_all_four_room_sound_work_records_candidate();
    D_0048BF60.bgm[2] = -1;
    D_0048BF60.bgm[1] = -1;
    D_0048BF60.bgm[0] = -1;
}

/* Clears the game's state for a new game. */
void func_005BA2B0(void) {
    initialize_seven_hundred_model_pointer_cache_slots_to_minus_one();
    initialize_sixty_four_motion_token_cache_slots_to_minus_one();
    zero_global_motion_resource_stores_and_reset_id_map_candidate();
    func_001B0230();
    func_001B02B0();
    func_001B1360();
    func_001B13D0();
    D_00306590.unk18 = 0;
    D_00306590.unk19 = 0;
    D_00306590.unk1A = 0;
    D_00306590.unk1C = 0;
    D_00306590.unk1E = 0;
    D_00306590.unk20 = 0;
    D_00306590.unk22 = 0;
    D_00306590.unk24 = 0;
    D_00306590.unk26 = 0;
    D_00306590.unk28 = 0;
    D_00306590.unk29 = 0;
#ifdef VERSION_F2
    memset(&D_0048BF60, 0, 0xD4);
#else
    memset(&D_0048BF60, 0, sizeof(D_0048BF60));
#endif
    func_005BA390();
    set_rgb_palette_entry_and_publish_opaque_color(0);
    initialize_cached_render_mode_and_default_parameters(0);
    flCompact();
    clear_room_owned_entity_registry_and_pending_message_buffers();
}

void initialize_scenario_service_state_model_arena_and_cleanup_callback_candidate(void) {
    func_005BA2B0();
    clear_two_scene_state_blocks();
    D_00306590.unk0 = 1;
    D_0023BB94 = 0;
    set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0);
    initialize_model_part_record_arena_candidate(0x12C0);
    clear_float_overlay_state_and_status_candidate();
    D_00306590.unk10[2] = 0;
    route_session_operation_to_overlay_entry_8101D0_or_811BB0(0);
    set_resident_callback_slot_cleanup_function_candidate(4, func_005CD880);
    D_00306659[0] = 1;
}

#ifdef VERSION_F2
s32 func_1AC0A0(void);
void func_1AC0F0(void);
void func_005CEED0(void);
void sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CF3D0(void);
void func_005CF640(void);
void func_005CEB70(void);
void func_005CFFF0(void);
void func_005D3A00(void);
void func_005D3D80(void);
void f2_func_005CE900(void);
#endif
void dispatch_scenario_phase(void) {
    route_enabled_session_operation_to_810200_or_811DE0();
#ifdef VERSION_F2
    if (func_1AC0A0() == 0) {
#endif
    advance_queued_text_lifetimes_fades_and_gameplay_ui_gate_candidate();
    switch (D_0048BF60.state) {
    case 0:
        sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate();
        break;
    case 1:
        load_scenario_stage_resources_then_enter_active_primary_two_candidate();
        break;
    case 2:
#ifdef VERSION_F2
            func_005CEED0();
#else
        GameState_Playing();
#endif
        break;
    case 3:
#ifdef VERSION_F2
            sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CF3D0();
#else
        sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CE080();
#endif
        break;
    case 4:
#ifdef VERSION_F2
            func_005CF640();
#else
        sequence_six_phase_scenario_shutdown_restore_and_actor_reload_candidate();
#endif
        break;
    case 5:
        finish_scenario_primary_five_cleanup_and_request_primary_seven_candidate();
        break;
    case 6:
        request_scenario_exit_primary_c_when_control_byte_f9_set_candidate();
        break;
    case 7:
        func_005CE900();
        break;
    case 8:
#ifdef VERSION_F2
            func_005CEB70();
#else
        func_005CDA50();
#endif
        break;
    case 12:
#ifdef VERSION_F2
            func_005CFFF0();
#else
        func_005CECA0();
#endif
        break;
    case 13:
#ifdef VERSION_F2
            func_005D3A00();
#else
        func_005D25D0();
#endif
        break;
    case 14:
#ifdef VERSION_F2
            func_005D3D80();
#else
        func_005D2A90();
#endif
        break;
    case 15:
#ifdef VERSION_F2
            f2_func_005CE900();
#else
        teardown_scenario_services_and_choose_runtime_mode_specific_callback_install_candidate();
#endif
        return;
    }
#ifdef VERSION_F2
    }
    func_1AC0F0();
#endif
    route_enabled_session_operation_to_810840_or_812920();
}

/* The next room on the way from room `from` to `to` (scenario table D_006D8EB0): a direct link
   (3-byte entries, -1 ends) gives its door in *next; else a search (func_005CCF30). -1 when
   already there. */
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    s32 steps;
    s8 *tbl = D_006D8EB0[D_003065AA[0]];
    s8 *p;
    s8 r;

    steps = 0;
    if (from == to) {
        return -1;
    }
    if ((p = find_route_graph_node_list_by_signed_id_candidate(from, tbl)) != NULL) {
        goto test;
    loop:
        if (to == p[0]) {
            *next = p[2];
            return to;
        }
        p += 3;
    test:
        if (p[0] != -1) {
            goto loop;
        }
    }
    r = func_005CCF30(from, to, tbl, 0, &steps);
    *next = steps - 1;
    return r;
}

void scenario_task_callback(Task *t) {
    switch (t->step) {
    case 0:
        initialize_scenario_service_state_model_arena_and_cleanup_callback_candidate();
        t->step++;
        break;
    case 1:
        dispatch_scenario_phase();
        break;
    }
}

void set_scenario_primary_and_clear_three_subphases_and_timer_candidate(s8 state) {
    D_0048BF60.state = state;
    D_0048BF60.step3 = 0;
    D_0048BF60.step2 = 0;
    D_0048BF60.step = 0;
    D_0048BF60.timer = 0;
}

/* State 0: the game starts. */
void sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate(void) {
    switch (D_0048BF60.step) {
    case 0:
        D_00306590.unk19 = 0;
        D_0023BE98 = 0;
        if (D_00306590.online == 1) {
            D_0048BF60.step++;
            break;
        }
        func_001B69A0(1);
        if (D_002F88B0[VER(0x20, 0x22)] != 0) {
            if (D_00306590.unk19 != 0) {
                D_0048BF60.unk29 = 0;
                D_00306590.unk19 = 0;
            }
            reset_pools_initialize_roster_and_session_actor_flags_candidate();
            func_0034E9E0();
            prepare_current_scenario_resource_subsystems_candidate();
            func_005BA9D0();
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(8);
        } else {
            if (D_00306590.unk19 != 0) {
                D_00306590.unk19 = 0;
                D_0048BF60.unk29 = 1;
            }
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xE);
        }
        AdxDelete__Fv();
        break;
    case 1:
        D_0048BF60.step++;
        break;
    case 2:
        set_session_byte_3243CD();
        func_001B69A0();
        if (D_00306590.unk19 != 0) {
            D_00306590.unk19 = 0;
            D_0048BF60.unk29 = 1;
        }
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(5);
        break;
    }
}

void initialize_scenario_from_launch_record_and_room_zero_candidate(GameState *g) {
    D_00306590.unk1C = 0;
    D_00306590.unk1A = D_002F88B0[3];
}

#ifdef NON_MATCHING /* first draft; 125 instructions differ (original: 281) */

/* State 14: an event (a movie with the game paused behind it), then on to state 1. */
void func_005D2A90(void) {
    GameState *g = &D_0048BF60;
    u32 i;
    s32 n;

    switch (g->step) {
    case 0:
        initialize_scenario_from_launch_record_and_room_zero_candidate(g);
        D_0048BF60.unk29 = 0;
        reset_pools_initialize_roster_and_session_actor_flags_candidate();
        prepare_current_scenario_resource_subsystems_candidate();
        g->unkA = 0;
        g->unkC = 0;
        g->step++;
        break;
    case 1:
        if (get_session_mode_byte() == 1) {
            g->step += 5;
            break;
        }
        if (D_00306590.unk1A != 1) {
            g->step += 5;
            break;
        }
        g->timer = 0;
        g->step++;
        start_owned_e3_mix_adx_on_channel_zero_candidate(1);
        break;
    case 2:
        if (query_prepared_stream_channel_start_readiness_candidate(0) != 0) {
            D_00306590.unk3C = 1;
            func_00349D00();
            g->step++;
        }
        break;
    case 3:
        if (func_0034A290() == 2) {
            conditionally_release_stream_start_wait_candidate(0);
            g->step++;
        }
        break;
    case 4:
        if (func_0034A2F0() == 0) {
            D_00306590.unk3C = 0;
            func_00349E20();
            g->timer = 0x28;
            g->step++;
            break;
        }
        if (g->unkA == 1) {
            D_00306590.unk3C = 0;
            func_00349E20();
            stop_three_stream_channels_in_status_three_candidate();
            g->timer = 0x5A;
            g->step++;
        }
        if (D_003064D0[0] & 0x8000) {
            g->unkA = 1;
        }
        break;
    case 5:
        if (--g->timer == 0) {
            g->step++;
            stop_three_stream_channels_in_status_three_candidate();
        }
        break;
    case 6:
        Script_RunRoomStart();
        if (return_disabled_resident_feature_query_zero_candidate(0x62) == 0 && D_0023BD7C != D_0023BD78) {
            func_005D2920(D_0023BD7C);
            g->step++;
            break;
        }
        while (D_0023BD7C != D_0023BD78) {
            Msg_ShowNext(D_0023BD7C);
        }
        g->unk28 = 0;
        g->unkCA = 0;
        g->step += 3;
        g->unkC = 5;
        break;
    case 7:
        if (query_prepared_stream_channel_start_readiness_candidate(1) != 0) {
            D_00306590.unk3C = 1;
            if (D_0023BD7C != D_0023BD78) {
                Msg_ShowNext(D_0023BD7C);
                Msg_Finish();
                func_00349B40();
            }
            g->step++;
        }
        break;
    case 8:
        if (func_0034A2F0() == 0) {
            g->step++;
            g->unkC = 10;
            g->unk28 = 0;
            g->unkCA = 0;
            func_00349E20();
            stop_three_stream_channels_in_status_three_candidate();
            clear_resident_text_queue_work_only_candidate();
            break;
        }
        if (g->step2 == 0 && func_0034A290() == 2) {
            conditionally_release_stream_start_wait_candidate(1);
            g->step2 = 1;
        }
        func_005BDC80();
        if (get_session_mode_byte() == 1) {
            n = 0;
            for (i = 0; i < D_0023BE14; i++) {
                if (g->unkCB & (1 << i)) {
                    n++;
                }
            }
            if (n == D_0023BE14) {
                func_00349E20();
                stop_three_stream_channels_in_status_three_candidate();
                break;
            }
        } else if (g->unkC != 0) {
            func_00349E20();
            stop_three_stream_channels_in_status_three_candidate();
            break;
        }
        if (D_003064D0[0] & 0x8000) {
            if (get_session_mode_byte() == 1) {
                route_registry_member_state_type_one_notice(2);
            } else {
                g->unkC = 5;
            }
        }
        break;
    case 9:
        func_001BA7A0(6);
        if (--g->unkC == 0) {
            cancel_profile_fade_and_clear_fullscreen_fade_candidate();
            refresh_room_selection_and_four_actor_room_ids_candidate();
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(1);
        }
        break;
    }
}
#endif

#pragma push

#pragma optimize_for_size off

/* Draws n sprites in color (blend mode 5, or 1 when opaque); the original's loop jumps to its
   test first, as pools.c's draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate. */
void func_005D1B20(Sprite2 *s, s32 n, u32 color, s32 opaque) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    u32 tex;
    SpriteBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    SpritePicW *d;
    s32 i;

    i = 0;
    goto test;
loop: {
    if (s->kind == 0) {
        d = &D_006D8F80[s->id];
        tex = D_0023BEA4[d->tex + 3];
        qp = &q;
        if (tex != 0) {
            if (opaque == 0) {
                publish_combined_render_mode_from_two_lookup_tables(4, 5);
            } else {
                publish_combined_render_mode_from_two_lookup_tables(4, 1);
            }
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
            flSetRenderState(4, tex);
            qp->x = s->x;
            qp->y = s->y;
            qp->w = s->w;
            qp->h = s->h;
            qp->color = color;
            if (s->flip) {
                qp->u0 = d->u + d->w - 1;
                qp->u1 = d->u;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            } else {
                qp->u0 = d->u;
                qp->u1 = d->u + d->w - 1;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            }
            emit_textured_sprite_from_signed_halfword_descriptor_candidate(qp);
        }
    } else {
        publish_combined_render_mode_from_two_lookup_tables(4, 5);
        b.x0 = s->x;
        b.y0 = s->y;
        b.x1 = b.x0 + s->w;
        b.y1 = b.y0 + s->h;
        b.color = color;
        net_flps0004(&b);
    }
    i++;
    s++;
}
test:
    if (i < n) {
        goto loop;
    }
}

#pragma pop

/* Kevin (character 1) is playing. */
s32 func_005D2860(void) {
    s32 i;

    if (get_session_mode_byte() == 1) {
        for (i = 0; i < 4; i++) {
            if (D_00825400[i][0] == 1) {
                return 1;
            }
        }
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (D_00476DD0[i].unkB98 == 1) {
            return 1;
        }
    }
    return 0;
}

/* The music for the rooms that start with some (the event's arg is unused). */
void func_005D2920(s16 a) {
    switch (D_00306590.unk1A) {
    case 1:
        if (func_005D2860() == 0) {
            prepare_stream_channel_afs_start_with_armed_start_wait_candidate(1, 0, (s32)D_006DA350[D_00476DD0[D_0048BF60.unk1D].unkB98], 0);
        } else {
            prepare_stream_channel_afs_start_with_armed_start_wait_candidate(1, 0, (s32)D_006DA370[D_00476DD0[D_0048BF60.unk1D].unkB98], 0);
        }
        break;
    case 2:
        break;
    case 0x1C:
        prepare_stream_channel_afs_start_with_armed_start_wait_candidate(1, 0, (s32)D_0070AEA0, 0);
        break;
    case 0x23:
        prepare_stream_channel_afs_start_with_armed_start_wait_candidate(1, 0, (s32)D_0070AEC0, 0);
        break;
    case 0x29:
        prepare_stream_channel_afs_start_with_armed_start_wait_candidate(1, 0, (s32)D_0070AEE0, 0);
        break;
    }
}

void refresh_room_selection_and_four_actor_room_ids_candidate(void) {
    s32 i;
    u8 id;

    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    func_006200C0();
    func_005BA9D0();
    if (D_0023BB98 == 0) {
        id = D_0048AC10.players[D_0048BF60.unk1D][1];
        if (id != 0) {
            D_00306590.unk1C = id;
            for (i = 3; i >= 0; i--) {
                D_00476DD0[i].unk1E2 = D_0048AC10.players[i][1];
            }
        } else {
            for (i = 3; i >= 0; i--) {
                D_00476DD0[i].unk1E2 = D_00306590.unk1C;
            }
        }
    }
    D_00306590.unk1E = D_0048AEB0[D_00306590.unk1C];
}

void func_005BA9D0(void) {
    s32 i;
    DrawObjFull *obj;

    D_00306590.unk10[2] = 2;
    read_shared_vblank_counter_without_advancing_game_state();
    for (i = 0, obj = D_00476DD0; i < (s32)D_0023BE14; i++, obj++) {
        load_voice_archive_slot_and_publish_loaded_identifier_byte_candidate(i, obj->unkB98);
    }
    set_rgb_palette_entry_and_publish_opaque_color(0);
    initialize_scene_stream_stage_once_using_flag43fe_candidate();
    for (i = 0, obj = D_00476DD0; i < (s32)D_0023BE14; i++, obj++) {
        obj->kind = i;
    }
    compact_resource_heap_around_two_resource_setup_stages_candidate();
    func_005BA810();
    for (i = 0, obj = D_00476DD0; i < (s32)D_0023BE14; i++, obj++) {
        load_actor_selected_weapon_sound_bank_synchronously_candidate(obj);
        load_actor_character_voice_bank_into_slot_four_plus_actor_candidate(obj);
    }
    func_001AFBB0();
    reset_actor_progression_modifiers_for_configured_actor_count_candidate();
    initialize_scenario_resource_records_tables_and_actor_grants_candidate();
    func_0067B2C0();
    decode_nested_npc_set_file_into_at_most_sixty_four_spawn_records_candidate();
    load_scenario_emd_records_and_expand_selected_spawn_group_candidate();
    load_asset_with_callback();
    Script_RunRoomRoutine1();
    load_single_mode_navigation_resource_and_initialize_owned_overlay_consumers_candidate();
    cache_ten_localized_resource_strings_in_bounded_slots_candidate();
    load_scenario_message_binary_with_optional_u_variant_candidate();
    load_current_scenario_rtp_file_into_shared_route_buffer_candidate();
    load_scenario_enemy_placement_epp_or_write_minus_one_marker_candidate();
    release_first_matching_asset_for_each_key_in_range_candidate(0x2600, 2);
    func_001D5200();
    flCompact();
    load_scenario_door_records_and_initialize_admission_bytes_candidate();
    clear_sixty_four_position_record_pool_candidate();
    func_0060DE80();
    read_shared_vblank_counter_without_advancing_game_state();
    D_00306590.unk10[2] = 0;
    D_00306590.unk3E = 0;
}

void initialize_scene_stream_stage_once_using_flag43fe_candidate(void) {
    if (D_00306590.unk3E == 0) {
        draw_status_sprite_three_passes_after_frame_drain_candidate();
        D_00306590.unk3E = 1;
    }
}

void compact_resource_heap_around_two_resource_setup_stages_candidate(void) {
    flCompact();
    load_current_selection_texture_list_at_key_2000_candidate();
    load_default_texture_list_at_key_2500_candidate();
    flCompact();
}

void func_005BA810(void) {
    DrawObjFull *obj;
    s32 i;
    s32 mode = D_0048BF60.unk20[D_0048BF60.unk27];
    u8 *ids;

    if (is_session_submode_1_or_2() == 0) {
        ids = D_006D8630[mode];
        ids++;
    }
    for (obj = D_00476DD0, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        ensure_actor_model_resource_slot_candidate(i, obj);
        if (D_00306590.unk17 == 0 && func_00347340(obj, 0, obj->unkB98) != 0) {
            func_00347580(obj, obj->kind);
        }
        if (is_session_submode_1_or_2() == 1) {
            get_session_mode_byte();
            ids = D_006D8630[mode];
            if (mode == 3) {
                ids += (D_00476DD0[i].unkB98 & 1) * 4;
            } else {
                ids += i * 4;
            }
            ids++;
        }
        if (D_002F88D0[0] == 0) {
            obj->unk1E2 = *ids;
        }
    }
    flCompact();
    load_common_player_motion_once_and_reset_pair_cursors_candidate();
    load_scenario_numbered_motion_table_into_sparse_bank_candidate(D_00306590.unk1A);
    flCompact();
    libsnap_send_op04_create_slot();
    flCompact();
    queue_stream_request_2a00_if_online(D_00306590.unk1A);
    construct_scenario_object_bank_under_texture_key_2a00_candidate(D_00306590.unk1A);
    flCompact();
}

#ifdef VERSION_F2
void func_0063F970(DrawObjFull *obj);
#endif
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void) {
    u32 i;

    for (i = 0; i < D_0023BE14; i++) {
#ifdef VERSION_F2
        func_0063F970(&D_00476DD0[i]);
#else
        reset_active_actor_progression_and_temporary_modifiers_from_runtime_category_table_candidate(&D_00476DD0[i]);
#endif
    }
}

void reload_current_scene_and_reinitialize_roster_actor_bindings_candidate(void) {
    s32 i;
    DrawObjFull *obj;

    close_pending_sound_bank_loader_and_reset_queue_context_candidate();
    read_shared_vblank_counter_without_advancing_game_state();
    initialize_scene_stream_stage_once_using_flag43fe_candidate();
    load_common_player_motion_once_and_reset_pair_cursors_candidate();
    Script_StartIdleThreads();
    ensure_room_resources_for_cache_key(D_00306590.unk1A, D_00306590.unk1C, D_00306590.unk1E);
    refresh_selected_spk_and_spm_actor_and_common_resource_tables_candidate();
    for (i = 0, obj = D_00476DD0; i < (s32)D_0023BE14; i++, obj++) {
        ensure_actor_model_resource_slot_candidate(i, obj);
    }
    read_shared_vblank_counter_without_advancing_game_state();
}

#ifdef VERSION_F2
void func_1B2B20(void);
void func_006965E0(void);
void func_00662DC0(void);
void rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate(void);
void func_006897A0(void);
void func_006402B0(void);
void func_00688AE0(void);
void func_00651340(void);
void Players_Update(void);
void func_00346810(void);
void func_00346900(void);
void func_00346990(void);
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void);
void func_00651660(void);
void func_34AC40(void);
void func_1B8E30(void);
void func_006BA8C0(void);
void flCompact(void);
void func_006AB4E0(s32 n);
void func_1DABC0(DrawObjFull *o);
#endif
void finalize_room_loading_and_recreate_actor_resource_instances_candidate(void) {
#ifdef VERSION_F2
    DrawObjFull *p;
    s32 i;

#endif
    read_shared_vblank_counter_without_advancing_game_state();
    flCompact();
    reload_common_and_character_motion_banks_when_room_selector_changes();
    flCompact();
#ifdef VERSION_F2
    func_1B2B20();
#else
    func_001B1E70();
#endif
    reconcile_mode_one_asset_caches_against_two_requested_room_lists_candidate();
#ifdef VERSION_F2
    func_006965E0();
#else
    instantiate_current_room_and_admitted_remote_emd_actor_nodes_and_sound_set_candidate();
#endif
    flCompact();
    broadcast_state2_members();
#ifdef VERSION_F2
    func_00662DC0();
#else
    instantiate_enabled_auxiliary_actor_descriptors_for_room_policy();
#endif
    flCompact();
    rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate();
    clear_contact_registry_and_auxiliary_collision_boundary_candidate();
    func_006897A0();
    load_relocate_and_dispatch_room_sections_through_owned_callback_table_candidate();
    apply_pending_actor_bound_scene_transition_control_candidate();
    flCompact();
#ifdef VERSION_F2
    func_006402B0();
#else
    Players_RoomStart();
#endif
    ItemObj_RemakeRoom();
#ifdef VERSION_F2
    func_00688AE0();
#else
    RoomObj_SetUpRoom();
#endif
    func_00651340();
    Players_Update();
    func_00346810();
    func_00346900();
    func_00346990();
    postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate();
    func_00651660();
#ifdef VERSION_F2
    func_34AC40();
#else
    func_003478F0();
#endif
    initialize_scene_texture_color_and_render_program_workers_candidate();
#ifdef VERSION_F2
    func_1B8E30();
    for (i = 0, p = D_00476DD0; i < 8; i++, p++) {
        if (p->active != 0) {
            func_1DABC0(p);
        }
    }
#else
    initialize_four_room_sound_records_and_enqueue_room_cue_candidate();
#endif
    read_shared_vblank_counter_without_advancing_game_state();
    invoke_overlay_810F40_only_in_session_mode1();
#ifdef VERSION_F2
    func_006BA8C0();
#endif
    admit_map_room_and_mark_its_door_record_groups_candidate(D_00306590.unk1C);
    func_006AB4E0(-1);
    D_00306590.unk3E = 0;
}

/* State 1's start: the room, then a fade in. */
void load_scenario_stage_resources_then_enter_active_primary_two_candidate(void) {
    D_00306590.unk10[2] = 1;
    D_0048BF60.unk64 = 1;
    reload_current_scene_and_reinitialize_roster_actor_bindings_candidate();
    finalize_room_loading_and_recreate_actor_resource_instances_candidate();
    D_0048BF60.unk64 = 0;
    func_00345480();
    start_float_overlay_fall_with_session_shifted_duration_candidate(0x10, 0xFF000000);
    set_scenario_primary_and_clear_three_subphases_and_timer_candidate(2);
    AdxDelete__Fv();
    select_font_six_then_reset_text_render_workspace_and_register_draw_callback();
    D_00306590.unk10[2] = 0;
}

/* Leaving a room: the characters hidden, and the room's things, effects, routes and the rest
   cleared (less of it when a message is to play in it). */
void hide_roster_and_teardown_room_resources_by_transition_flags_candidate(void) {
    s32 i;
    DrawObjFull *o;

    clear_text_queue_and_unregister_message_draw_callback_candidate();
    func_003419C0();
    for (i = 0, o = D_00476DD0; i < (s32)D_0023BE14; i++, o++) {
        o->visible = 0;
    }
    D_00470090[1] = 0;
    Enemy_SaveRoomToSets();
    func_00652360();
    if (D_0023BB98 == 1) {
        release_two_scene_models_and_resource_range_candidate();
        release_ten_secondary_actor_models_and_select_resource_range_candidate(0);
        release_linked_scene_models_and_select_primary_resource_range_candidate(0);
    } else {
        if ((s8)D_0048BF60.unk65 != 0) {
            release_two_scene_models_and_resource_range_candidate();
        }
        if (D_0048BF60.unk28 != 0) {
            release_linked_scene_models_and_select_primary_resource_range_candidate(0);
            clear_motion_and_scene_resource_selectors_and_reset_id_arrays();
            release_ten_secondary_actor_models_and_select_resource_range_candidate(0);
        } else {
            release_linked_scene_models_and_select_primary_resource_range_candidate(1);
            release_ten_secondary_actor_models_and_select_resource_range_candidate(1);
        }
    }
    trim_inactive_model_part_arena_tail_after_highest_marked_span();
    func_00551DB0();
    func_005A9740();
    func_00590B60();
    func_006200C0();
    func_00543580();
    cleanup_callback_banks_by_session_state_and_run_saved_phase_callbacks_candidate();
    clear_four_large_callback_records();
    reset_runtime_route_point_records_and_count_candidate();
    func_00543D00();
    func_0067B520();
    func_006631B0();
    clear_contact_registry_and_auxiliary_collision_boundary_candidate();
    if (is_idle() == 1) {
        clear_single_room_navigation_banks();
    }
    flCompact();
}

/* The message's 16 extra things (0x11A0 bytes each, type 10), cleared, when it has its characters. */
void initialize_sixteen_category_ten_model_work_records_when_session_gate_enabled(DrawObjFull *o) {
    u8 *p;
    s32 i;

    if (D_0048BF60.unk28 != 0) {
        D_0035FFD0.things = o;
        for (i = 0, p = (u8 *)o; i < 0x10; i++, p += 0x11A0) {
            memset(p, 0, 0x11A0);
            p[2] = 10;
        }
    }
}

/* The message's work memory and its 8 characters, cleared. */
void initialize_temporary_scene_actor_storage_candidate(void) {
    s32 i;
    DrawObjFull *o;

    memset((void *)(D_00306590.unk4C + 0x2FF000), 0, 0x20000);
    D_0035FFD0.objs = (void *)(D_00306590.unk4C + 0x31F000);
    for (i = 0, o = D_0035FFD0.objs; i < 8; i++, o++) {
        memset(o, 0, sizeof(DrawObjFull));
        o->kind = i;
    }
    initialize_sixteen_category_ten_model_work_records_when_session_gate_enabled(o);
}

/* The message's scene: its room, its things and their sets (1: not ready yet). */
s32 func_005BC430(void) {
    s32 i;
    u8 *t;
    s32 j;

    if (D_0035FFD0.kind == 1) {
        Msg_LoadShown(0);
        return 0;
    }
    if (func_005BCD80() != 0) {
        return 1;
    }
    func_005903A0();
    clear_thirty_two_cutscene_light_start_end_record_pairs();
    clear_camera_curve_channel_state_108_bytes_candidate();
    initialize_cutscene_keyed_fullscreen_color_and_clear_track_pointer_candidate(0xFF000000);
    func_0064A670();
    D_00306590.unk1A = D_0035FFD0.room2[0];
    D_00306590.unk1C = D_0035FFD0.room2[1];
    D_00306590.unk1E = D_0035FFD0.room2[2];
    if (D_0023BB98 == 1) {
        release_special_mode_scene_models_and_reset_three_ids_candidate();
    }
    ensure_room_resources_for_cache_key(D_0035FFD0.room2[0], D_0035FFD0.room2[1], D_0035FFD0.room2[2]);
    func_005BF950();
    load_model_motion_pair();
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    initialize_scene_texture_color_and_render_program_workers_candidate();
    load_demo_motion_triple(D_00306590.unk1A, D_0035FFD0.a, D_0035FFD0.b, D_0035FFD0.who);
    for (i = 0, t = D_0035FFD0.things; i < D_0035FFD0.unk18; i++, t += 0x11A0) {
        load_indexed_cutscene_texture_list_at_key_3000_plus_eight_index_candidate(i, *(u16 *)(t + 0x1180));
        send_op0b_small(t, i, *(u16 *)(t + 0x1180));
        for (j = 0; j < 8; j++) {
            t[8 + j] = 1;
        }
    }
    load_demo_bg_motion(D_00306590.unk1A, D_0035FFD0.a, D_0035FFD0.b, D_0035FFD0.who);
    for (j = 0; j < 0x10; j++) {
        for (i = 0; i < D_0035FFD0.sets[j].n; i++) {
            func_0064A6F0(D_0035FFD0.sets[j].id, D_0035FFD0.a, D_0035FFD0.sets[j].a[i][0], D_0035FFD0.sets[j].b[i][0]);
        }
    }
    load_current_selection_texture_list_at_key_2400_candidate();
    build_and_send_list_screen_msg();
    load_scenario_dm_event_file_into_selected_workspace_candidate(0);
    return 0;
}

/* The demo stream (1) resumes. */
void call_stream_channel_operation1adf50_for_channel_one_candidate(void) {
    restore_channel_current_level_clear_pause_flag_and_unpause_candidate(1);
}

/* The demo stream (1) is let go. */
void stop_stream_channel_one_adapter_candidate(void) {
    stop_stream_channel_after_backend_noop_candidate(1);
}

#pragma push

#pragma optimization_level 4

/* Each frame of a message: the next scene when its time comes (or both its move lists ended),
   then the scene's moves due now. */
void func_005BDD10(void) {
    MsgScene *e;
    MsgMove *m;
    u16 t;
    u16 now;
    s32 i;

    e = D_0023BD60;
    if (e != NULL) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (D_0023BE7C->ended == 3 || t == now) {
            D_0023BE7C->ended = 0;
            if (e->time == 0xFFFF) {
                e = NULL;
            } else {
                RoomLight_SetCurrent(e->kind);
                D_0023BE7C->scene = e->scene;
                e++;
            }
        }
    }
    D_0023BD60 = e;
    for (i = 0; i < 2; i++) {
        m = D_003613B0[D_0023BE7C->scene][i];
        if (m == NULL) {
            continue;
        }
        t = m->time;
        now = D_0023BE7C->frames;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            func_005903E0(m);
            m++;
            if (m->time == 0xFFFF) {
                m = NULL;
                D_0023BE7C->ended |= 1 << i;
            }
        }
        D_003613B0[D_0023BE7C->scene][i] = m;
    }
}

#pragma pop

/* Each frame of a message: the sets' moves due now. */
#ifdef NON_MATCHING   /* register allocation of the loop pointers (20 differ) */
void consume_seven_cutscene_entity_streams_at_exact_frame_candidate(void) {
    MsgSetMove *m;
    s32 i;
    s32 j;
    u16 t;
    MsgSetMove **pp;
    MsgSetMove **row;
    s8 *ty;
    u16 now;
    s32 *id;

    for (i = 0; i < D_0035FFD0.unk16; i++) {
        row = D_00360E80[i];
        ty = &D_0035FFD0.sets[i].type;
        id = &D_0035FFD0.sets[i].id;
        for (j = 0; j < 7; j++) {
            pp = &row[j];
            m = *pp;
            if (m == NULL) {
                continue;
            }
            now = D_0023BE7C->frames;
            t = m->time;
            if (D_00306590.unkC != 0) {
                t >>= 1;
                now >>= 1;
            }
            if (t == now) {
                switch (*ty) {
                case 0:
                case 1:
                case 2:
                    apply_seven_cutscene_actor_command_kinds_candidate(*id, m);
                    break;
                }
                m++;
                if (m->time == 0xFFFF) {
                    m = NULL;
                }
            }
            *pp = m;
        }
    }
}
#endif

/* Each frame of a message: the things' moves due now. */
#ifdef NON_MATCHING   /* the field pointers' stack slots and registers (247 vs 248) */
void consume_seven_cutscene_model_object_command_streams_candidate(void) {
    MsgThing *things = D_0035FFD0.things;
    MsgThing *t;
    MsgThingMove *m;
    MsgThingMove **pp;
    u16 tm;
    u16 now;
    s32 i;
    s32 j;
    s32 *px;
    s32 *py;
    f32 *pz;
    s16 *r0;
    s16 *r1;
    s16 *r2;
    void **pl;
    s32 *pu;

    for (i = 0; i < D_0035FFD0.unk18; i++) {
        t = &things[i];
        px = &t->x;
        py = &t->y;
        pz = &t->z;
        r0 = &t->rot[0];
        r1 = &t->rot[1];
        r2 = &t->rot[2];
        pl = &t->placed;
        pu = &t->unk117C;
        for (j = 0; j < 7; j++) {
            pp = &D_00360AE0[i][j];
            m = *pp;
            if (m == NULL) {
                continue;
            }
            now = D_0023BE7C->frames;
            tm = m->time;
            if (D_00306590.unkC != 0) {
                tm >>= 1;
                now >>= 1;
            }
            if (tm == now) {
                switch (m->op) {
                case 0:
                    t->on = 1;
                    t->shown = 1;
                    *px = m->a;
                    *py = m->b;
                    *pz = m->z;
                    *r0 = (u32)(65536.0f * m->ang[0] / 360.0f + 0.5f);
                    *r1 = (u32)(65536.0f * m->ang[1] / 360.0f + 0.5f);
                    *r2 = (u32)(65536.0f * m->ang[2] / 360.0f + 0.5f);
                    *pl = m;
                    t->flags |= 2;
                    break;
                case 2:
                    t->flags |= 1;
                    *pu = m->a;
                    break;
                case 3:
                    if (m->a != 0) {
                        if (m->b != 0) {
                            derive_attachment_pose_from_normalized_parent_node_basis_scaled_offset_and_local_rotation(t, (s32)D_0035FFD0.things + m->who * 0x11A0, m, m->a - 1);
                        } else {
                            derive_attachment_pose_from_normalized_parent_node_basis_scaled_offset_and_local_rotation(t, D_0035FFD0.sets[m->who].id, m, m->a - 1);
                        }
                    }
                    break;
                case 1:
                    t->shown = m->a;
                    break;
                }
                m++;
                if (m->time == 0xFFFF) {
                    m = NULL;
                }
            }
            *pp = m;
        }
    }
}
#endif

/* Each frame of a message: the effects due now. */
void dispatch_cutscene_actor_resource_event_records_once_candidate(void) {
    MsgFxPos pos;
    MsgFxRot rot;
    MsgEffect *e;
    s32 i;
    u16 t;
    u16 now;
    s32 n;

    e = D_0023BD70;
    if (e == NULL) {
        return;
    }
    for (i = 0; i < (u8)D_0035FFD0.unk2E; i++, e++) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            if (e->id & 0x8000) {
                func_005479C0(e->unk6 & 0x7FFF);
            } else {
                pos = e->pos;
                rot = e->rot;
                n = e->n - 1;
                if (n == 0) {
                    instantiate_table_driven_render_effect_or_delayed_effect_spawner((s16)e->id, 0, &pos.x, &rot.x);
                } else {
                    instantiate_table_driven_render_effect_or_delayed_effect_spawner((s16)e->id, get_scene_entity_model_node_candidate(e->unk6, n, e->unk22), &pos.x, &rot.x);
                }
            }
            e->time = 0xFFFF;
        }
    }
}

/* Each frame of a message: the lights' changes due now. */
void consume_two_cutscene_effect_streams_per_group_candidate(void) {
    MsgLightMove *m;
    s32 i;
    s32 j;
    MsgLightMove **row;
    MsgLightMove **pp;
    u16 t;
    u16 now;

    for (i = 0; i < D_0035FFD0.unk1C; i++) {
        row = D_003612A0[i];
        for (j = 0; j < 2; j++) {
            pp = &row[j];
            m = *pp;
            if (m == NULL) {
                continue;
            }
            now = D_0023BE7C->frames;
            t = m->time;
            if (D_00306590.unkC != 0) {
                t >>= 1;
                now >>= 1;
            }
            if (t == now) {
                bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate(m, i);
                m++;
                if (m->time == 0xFFFF) {
                    m = NULL;
                }
            }
            *pp = m;
        }
    }
}

/* Each frame of a message: the cuts due now. */
void func_005BEF10(void) {
    MsgCut *e;
    void *p;
    u16 t;
    u16 now;
    s32 i;

    e = D_0023BE8C;
    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.unk20; i++, e++) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            p = func_005C0C00(e->id);
            if (p != NULL) {
                install_camera_chunk_channels(p, e->flag, e->a, e->b);
            }
            e->time = 0xFFFF;
        }
    }
}

/* Each frame of a message: the scene effects due now. */
void func_005BEE70(void) {
    MsgSceneFx *e;
    u16 t;
    u16 now;
    s32 i;

    e = D_0023BD64;
    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.unk22; i++, e++) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            RoomLight_SetCurrent(e->kind);
            e->time = 0xFFFF;
        }
    }
}

/* (Nothing.) */
void func_005BDD00(void) {
}

/* Each frame of a message: START (not in its first or last half second) asks to skip it. */
void func_005BEFD0(void) {
    s16 m[5];
    u16 now;
    u16 end;

    m[0] = D_0035FFD0.kind;
    m[1] = D_0035FFD0.a;
    m[2] = D_0035FFD0.b;
    m[3] = D_0035FFD0.who;
    m[4] = D_0035FFD0.who2;
    now = D_0023BE7C->frames;
    end = D_0023BE7C->count;
    if (D_00306590.unkC != 0) {
        now >>= 1;
        end >>= 1;
    }
    if (now >= 0x20 && end - now >= 0x20 && (D_003064D0[0] & 0x8000)) {
        optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(m);
    }
}

/* The message plays: (0) its text or movie starts, (1) its stream is ready, (2) the movie ends,
   (3) each frame until it's over. */
void func_005BD690(void) {
    s32 end;
    s32 i;

    switch (D_0023BE7C->sub) {
    case 0:
        if (D_0023BE7C->kind == 1) {
            if (D_0048BF60.unk3B == 1) {
                prepare_current_scene_adx_stream_from_scenario_name_table_candidate();
            } else {
                select_scene_list_adx_entries_and_restart_stream_candidate();
            }
        } else {
            prepare_current_scene_adx_stream_from_scenario_name_table_candidate();
        }
        D_0023BE7C->sub++;
        break;
    case 1:
        if (D_0023BE7C->kind == 1) {
            if (D_0048BF60.unk3B == 1 && query_prepared_stream_channel_start_readiness_candidate(1) == 0) {
                break;
            }
        } else if (query_prepared_stream_channel_start_readiness_candidate(1) == 0) {
            break;
        }
        if (D_0023BE7C->kind == 0) {
            D_0023BE7C->sub = 3;
            conditionally_release_stream_start_wait_candidate(1);
            start_float_overlay_fall_with_session_shifted_duration_candidate(1, 0xFF000000);
            initialize_cutscene_keyed_fullscreen_color_and_clear_track_pointer_candidate(0xFF000000);
        } else {
            func_00349B40();
            D_0023BE7C->sub++;
        }
        D_0023BE7C->frames = 0;
        D_0023BE7C->done = 0;
        D_0023BE7C->scene = 0;
        D_0023BE7C->ended = 0;
        break;
    case 2:
        if (func_0034A290() == 2) {
            D_0023BE7C->sub++;
            if (D_0048BF60.unk3B == 1) {
                conditionally_release_stream_start_wait_candidate(1);
            }
            if (D_0048BF60.unk3B > 1) {
                call_stream_channel_operation1adf50_for_channel_one_candidate();
            }
            initialize_cutscene_keyed_fullscreen_color_and_clear_track_pointer_candidate(0xFF000000);
            start_float_overlay_fall_with_session_shifted_duration_candidate(1, 0xFF000000);
        }
        break;
    case 3:
        end = 0;
        if (D_0023BE7C->kind != 0) {
            if (func_0034A2F0() == 0) {
                end = 1;
            }
        } else {
            end |= D_0023BE7C->done;
        }
        if (func_005C0C60() != 0) {
            D_0023BE7C->step++;
            D_0023BE7C->sub = 0;
            D_0023BE7C->sub2 = 0;
            D_0048BF60.unk3D[1] = 0;
            clear_resident_text_queue_work_only_candidate();
            stop_stream_channel_and_clear_engine_flag_candidate(1);
            stop_stream_channel_and_clear_engine_flag_candidate(2);
            flSndAllStop();
            if (D_0023BE7C->kind != 0) {
                func_00349DE0();
                func_00349E20();
                stop_stream_channel_one_adapter_candidate();
            }
            if (is_session_submode_1_or_2() == 1) {
                func_005C0E10();
            }
        } else if (end != 0) {
            if (D_0023BE7C->kind != 0) {
                func_00349DE0();
                stop_stream_channel_one_adapter_candidate();
            }
            D_0023BE7C->step++;
            D_0023BE7C->sub = 0;
            D_0023BE7C->sub2 = 0;
            D_0048BF60.unk3D[1] = 0;
            stop_stream_channel_and_clear_engine_flag_candidate(1);
            stop_stream_channel_and_clear_engine_flag_candidate(2);
            flSndAllStop();
            clear_resident_text_queue_work_only_candidate();
        } else {
            for (i = 0; i < 0x10; i++) {
                D_006D8A70[i]();
            }
            MsgCam_UpdateKeys();
            for (i = 0; i < D_0035FFD0.unk1C; i++) {
                interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate(i);
            }
            MsgCam_UpdateCut();
            func_001BA180();
            tick_scene_countdown_and_clear_completion_word();
            if (D_00306590.unkC != 0) {
                D_0023BE7C->frames += 2;
            } else {
                D_0023BE7C->frames += 1;
            }
            if (D_0023BE7C->frames >= D_0023BE7C->count) {
                D_0023BE7C->done = 1;
            }
        }
        break;
    }
}

/* While changing rooms: the queued messages play (1 once the queue is empty). */
s32 func_005BDA70(void) {
    s32 r;

    D_0023BE7C = &D_0035FFD0;
    r = 0;
    switch (D_0023BE7C->step) {
    case 0:
        D_0023BE7C->step++;
        break;
    case 1:
        func_005BD690();
        break;
    case 2:
        if (D_0023BD7C == D_0023BD78) {
            D_0023BE7C->step = 0;
            r = 1;
            break;
        }
        start_float_overlay_rise_with_session_shifted_duration_candidate(1, 0xFF000000);
        set_rgb_palette_entry_and_publish_opaque_color(0);
        D_0023BE7C->step++;
        D_0023BE7C->sub = 0;
        D_0023BE7C->sub2 = 0;
        D_0023BE7C->sub3 = 0;
        break;
    case 3:
        if (test_float_overlay_status_equals_63_candidate() == 0) {
            break;
        }
        stop_stream_channel_and_clear_engine_flag_candidate(1);
        stop_stream_channel_and_clear_engine_flag_candidate(2);
        Msg_ShowNext();
        if (D_0035FFD0.item == 0) {
            D_0035FFD0.owner = 0;
        } else {
            D_0035FFD0.owner = D_0048BBE0[D_0035FFD0.item];
        }
        memset(D_0035FFD0.sets, 0, 0x9D8);
        func_005BC7D0();
        hide_roster_and_teardown_room_resources_by_transition_flags_candidate();
        if (func_005BC430() != 0) {
            D_0048BF60.unk28 = 0;
            D_0048BF60.unkCA = 0;
        } else {
            D_0048BF60.unk28 = 1;
        }
        D_0023BE7C->step = 1;
        D_0023BE7C->sub = 0;
        D_0023BE7C->sub2 = 0;
        D_0023BE7C->sub3 = 0;
        select_font_six_then_reset_text_render_workspace_and_register_draw_callback();
        break;
    }
    return r;
}

/* The next queued message comes up: the players it's for (those near its item's owner, or
   all), the room, and its fade. */
#ifdef NON_MATCHING   /* regalloc in the player loop (11 differ) */
void collect_roster_for_cutscene_and_begin_scene_transition_candidate(void) {
    s32 i;
    s32 n;
    s32 cnt;
    s32 st;
    DrawObjFull *o;

    D_0048BF60.unk3A = 0;
    D_0048BF60.unk1E[0] = 0;
    D_0048BF60.unk3D[1] = 0;
    memset(&D_0035FFD0, 0, sizeof(D_0035FFD0));
    if (D_0023BD7C == D_0023BD78) {
        D_0048BF60.unk28 = 0;
        D_0048BF60.unkCA = 0;
        return;
    }
    Msg_ShowNext(D_0023BD7C);
    D_0048BF60.unk28 = 1;
    D_0048BF60.unkCA = 1;
    initialize_temporary_scene_actor_storage_candidate();
    if (D_0035FFD0.item == 0) {
        D_0035FFD0.owner = 0;
    } else {
        D_0035FFD0.owner = D_0048BBE0[D_0035FFD0.item];
    }
    cnt = D_0023BE14;
    D_0035FFD0.n = 0;
    for (i = 0, n = 0; i < cnt; i++) {
        o = &D_00476DD0[i];
        o->visible = 0;
        st = o->unkBA0;
        if (st & 0x5E0) {
            continue;
        }
        if (D_0035FFD0.who2 == 4 || D_0035FFD0.who2 == 5) {
            if (D_0035FFD0.owner == 0) {
                continue;
            }
            if (D_00476DD0[D_0035FFD0.owner - 1].unk1E2 != o->unk1E2) {
                continue;
            }
        } else if (D_0035FFD0.who2 == 6) {
            if (D_0035FFD0.owner - 1 != i && D_0048AC10.players[D_0035FFD0.owner - 1][1] != o->unk1E2) {
                continue;
            }
        }
        D_0035FFD0.chr[n] = o->unkB98;
        D_0035FFD0.status[n] = st;
        D_0035FFD0.pl[n] = o->kind;
        n++;
        D_0035FFD0.n++;
    }
    if (D_0035FFD0.owner != 0) {
        for (i = 0; i < D_0035FFD0.n; i++) {
            if (D_0035FFD0.pl[i] == D_0035FFD0.owner - 1) {
                D_0035FFD0.owner = i + 1;
                break;
            }
        }
    }
    D_0035FFD0.room[0] = D_00306590.unk1A;
    D_0035FFD0.room[1] = D_00306590.unk1C;
    D_0035FFD0.room[2] = D_00306590.unk1E;
    if (D_0035FFD0.kind != 1) {
        hide_roster_and_teardown_room_resources_by_transition_flags_candidate();
        func_005BC690();
        AdxDelete__Fv();
    } else {
        func_00341B50();
    }
    D_003AEF6C[0] = 0;
    D_003AEF70[0] = -1;
    if (func_005BC430() != 0) {
        D_0048BF60.unk28 = 0;
        D_0048BF60.unkCA = 0;
    }
    start_float_overlay_fall_with_session_shifted_duration_candidate(1, 0xFF000000);
    start_letterbox_alpha_ramp_with_selected_direction_candidate(1, 0);
    select_font_six_then_reset_text_render_workspace_and_register_draw_callback();
}
#endif

/* State 4: changing rooms: (0) out with a fade (or straight to 2 for a cut), (1) until the
   streams stop, (2) the old room goes, (3) the new one loads (func_005BDA70) and fades in, (4)
   online until everyone's there (else on to 5), (5) the room starts: the characters, the items,
   the fade in, back to state 2. */
void sequence_six_phase_scenario_shutdown_restore_and_actor_reload_candidate(void) {
    GameState *g = &D_0048BF60;
    DrawObjFull *p;
    s32 i;

    switch (D_0048BF60.step) {
    case 0:
        g->timer = 0;
        request_room_owner_by_session_mode_candidate(D_0048BF60.unk1D);
        close_pending_sound_bank_loader_and_reset_queue_context_candidate();
        if ((s8)g->unk65 != 0) {
            g->step = 2;
            break;
        }
        request_room_sound_final_variants_then_clear_work_pool_candidate();
        configure_stream_channel_level_ramp_candidate(0, 0, 10);
        configure_stream_channel_level_ramp_candidate(1, 0, 10);
        start_float_overlay_rise_with_session_shifted_duration_candidate(0x10, 0xFF000000);
        service_deferred_actor_interaction_room_flag_clears_candidate();
        g->step++;
        break;
    case 1:
        if (test_float_overlay_status_equals_63_candidate() != 0) {
            set_rgb_palette_entry_and_publish_opaque_color(0);
            func_00341B20();
            pause_ADXT_channel_and_set_engine_pause_flag_candidate(0);
            stop_stream_channel_and_clear_engine_flag_candidate(1);
            stop_stream_channel_and_clear_engine_flag_candidate(2);
            flSndAllStop();
            g->step++;
            break;
        }
        service_scenario_gameplay_workers_with_signed_control_flag_and_late_phase_gate_candidate();
        break;
    case 2:
        pause_ADXT_channel_and_set_engine_pause_flag_candidate(0);
        stop_stream_channel_and_clear_engine_flag_candidate(1);
        stop_stream_channel_and_clear_engine_flag_candidate(2);
        flSndAllStop();
        request_room_sound_final_variants_then_clear_work_pool_candidate();
        func_00348DA0();
        collect_roster_for_cutscene_and_begin_scene_transition_candidate();
        if (D_0048BF88[0] == 0) {
            start_float_overlay_rise_with_session_shifted_duration_candidate(0x10, 0xFF000000);
            g->step = 4;
            break;
        }
        select_font_six_then_reset_text_render_workspace_and_register_draw_callback();
        g->step++;
        break;
    case 3:
        if (func_005BDA70() != 0) {
            start_float_overlay_rise_with_session_shifted_duration_candidate(1, 0xFF000000);
            g->step++;
        }
        if (D_0035FFFF[0] != 1) {
            update_active_transition_actors_in_fixed_and_linked_sets_candidate(D_0035FFFF[0]);
            func_006897A0();
            func_0064A6E0();
            apply_376cf0_to_eight_active_transition_actor_records_candidate();
            func_00346900();
            func_00346990();
            apply_pose_work_to_visible_transition_actor_sets_candidate();
            apply_model_style_override_and_advance_interaction_records_candidate();
            service_active_category_ten_model_records_in_fixed_sixteen_slot_bank();
            func_005437C0();
            CpSnd_pause_on();
            run_four_active_large_callbacks();
        }
        break;
    case 4:
        if (g->unk29 != 0) {
            func_005BCBF0();
            g->unkA6 = 1;
            g->unkA7 = 0;
            D_00306590.unk1A = D_0035FFFB[0];
            route_session_operation_to_overlay_entry_810AC0_or_812B80();
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
            stop_port_zero_controller_vibration_candidate();
            break;
        }
        if (g->unkA7 != 0) {
            func_005BCBF0();
            g->unkA6 = 1;
            g->unk29 = 1;
            D_00306590.unk1A = D_0035FFFB[0];
            route_session_operation_to_overlay_entry_810AC0_or_812B80();
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
            stop_port_zero_controller_vibration_candidate();
            break;
        }
        func_00341B20();
        set_rgb_palette_entry_and_publish_opaque_color(0);
        g->step++;
        break;
    case 5:
        reset_room_entity_payload_and_owner_change_queue_counts();
        for (p = D_00476DD0, i = 0; i < 8; p++, i++) {
            release_actor_model_resource_slot_candidate(i, p);
        }
        release_motion_family_zero_and_clear_global_flag_candidate();
        hide_roster_and_teardown_room_resources_by_transition_flags_candidate();
        func_005BCBF0();
        D_0048BF50[0] = 0;
        if ((s8)g->unk65 != 0) {
            g->unk65 = 0;
            refresh_room_selection_and_four_actor_room_ids_candidate();
        } else {
            g->unk2B = 1;
        }
        if (D_0048BF60.unk37 == 0) {
            g->unk37 = 3;
        }
        reload_current_room_resources_and_publish_room_group_under_loading_gate_candidate();
        D_00306590.unk18 = 0;
        for (p = D_00476DD0, i = 0; i < 8; p++, i++) {
            load_actor_selected_weapon_sound_bank_synchronously_candidate(p);
        }
        Players_Update();
        func_006897A0();
        func_00346900();
        func_00346990();
        start_float_overlay_fall_with_session_shifted_duration_candidate(0x10, 0xFF000000);
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(2);
        AdxDelete__Fv();
        select_font_six_then_reset_text_render_workspace_and_register_draw_callback();
        ItemSlot_ClearAllReservations();
        service_room_entity_owner_changes_and_flush_queued_payloads();
        break;
    }
}

/* The first free player slot (its number goes into kind); NULL when all 8 are taken. */
DrawObjFull *find_inactive_temporary_scene_actor(void) {
    DrawObjFull *p = D_00360100[0];
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 8; i++, p++) {
        if (p->active == 0) {
            p->kind = i;
            return p;
        }
    }
    return NULL;
}

/* Adds v to the byte list D_0070E4F0. */
void append_scene_character_reservation_unchecked(u8 v) {
    D_0070E4F0[D_0023BE80] = v;
    D_0023BE80++;
}

/* Whether v is 0xFF or in one of the byte lists D_0070E510 and D_0070E4F0. */
s32 func_005C0020(s32 v) {
    s32 i;

    if (v == 0xFF) {
        return 1;
    }
    for (i = 0; i < D_0023BE84; i++) {
        if (D_0070E510[i] == v) {
            return 1;
        }
    }
    for (i = 0; i < D_0023BE80; i++) {
        if (D_0070E4F0[i] == v) {
            return 1;
        }
    }
    return 0;
}

/* The index of id in D_00358F00; 999 when it is not there. */
u16 func_005D1FF0(u16 id) {
    u16 r = 999;
    u16 i;
    s32 cur;

    for (i = 0; (cur = D_00358F00[i].id) != 999; i++) {
        if (id == cur) {
            r = i;
            break;
        }
    }
    return r;
}

extern s8 D_0070E650[];

/* Depth-first search of the scenario's route graph from room `from` to `to`: D_0070E650 holds the rooms on the way, so a
   room already on it is not entered again. Gives the neighbour to take next, and in *steps the door to use plus one
   (0 while nothing is found). */
s8 func_005CCF30(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps) {
    s32 i;
    s8 *p;

    for (i = 0; i < depth; i++) {
        if (D_0070E650[i] == from) {
            return -1;
        }
    }
    D_0070E650[depth] = from;
    if ((p = find_route_graph_node_list_by_signed_id_candidate(from, tbl)) != NULL) {
        for (; p[0] != -1 && *steps == 0; p += 3) {
            if (to == p[0]) {
                *steps = p[1] + 1;
            } else if (depth + 1 < 0x80) {
                func_005CCF30(p[0], to, tbl, depth + 1, steps);
            }
        }
        if (*steps != 0) {
            *steps = p[-1] + 1;
            return p[-3];
        }
    }
    return -1;
}

/* The byte after the first byte of the first string in list (NULL ends it) that starts with v;
   NULL when none does. */
static s8 *find_route_graph_node_list_by_signed_id_candidate(s8 v, s8 *strings) {
    s8 **list = (s8 **)strings;
    s8 *p;

    for (p = *list++; p != NULL; p = *list++) {
        if (*p++ == v) {
            return p;
        }
    }
    return NULL;
}

/* Whether the node list of from (in the scenario's route table) names the neighbour id. The callee above is static
   so that its registers are known here (the original keeps id in a2 across the call). */
s32 test_scene_route_node_edges_for_signed_byte_neighbor_candidate(s8 from, s8 id) {
    s8 *p = find_route_graph_node_list_by_signed_id_candidate(from, D_006D8EB0[D_003065AA[0]]);

    if (p != NULL) {
        for (; p[0] != -1; p += 3) {
            if (p[1] == id) {
                return 1;
            }
        }
    }
    return 0;
}

/* Counts in unk526 of D_0023BEA4's work the first three entries whose bit of unk525 is set and
   whose unk530 word is not 2. */
void func_005D2170(void) {
    u16 i;

    ((Work23BEA4 *)D_0023BEA4)->unk526 = 0;
    for (i = 0; i < 3; i++) {
        if (((Work23BEA4 *)D_0023BEA4)->unk525 & (1 << i)) {
            if (((Work23BEA4 *)D_0023BEA4)->unk530[i] != 2) {
                ((Work23BEA4 *)D_0023BEA4)->unk526++;
            }
        }
    }
}

/* Loads the picture named D_0070AC40 as resource 0x2600 unless it is loaded already. */
void func_005D21E0(void) {
    void *buf;

    if (rescache_lookup_current(0x2600) == 0) {
        buf = (void *)D_00306590.unk4C;
        if (gfx_decode_image_dispatch(D_0070AC40, buf, 1, 0) != 0) {
            rescache_alloc_load_variantA(0x2600, buf);
        }
    }
}

/* Draws the quad D_006D8F60 with resource 0x4000's texture when that is loaded. */
void func_005CEBF0(void) {
    u32 tex;

    tex = rescache_lookup_current(0x4000);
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
        emit_textured_sprite_from_signed_halfword_descriptor_candidate(&D_006D8F60);
    }
}

/* Draws the picture D_006D9A78 (0x20 by 0x19) and the two sprites of D_006D9A60, and steps the
   work's unk31C. */
void func_005D2050(void) {
    SpriteAt at;

    at.unk0 = 5;
    at.unk4 = ((Work23BEA4 *)D_0023BEA4)->unk31C;
    at.w = 0x20;
    at.h = 0x19;
    at.unk6 = 0;
    func_005D1D50(D_006D9A78, &at, 1, 0xFF804000, 0);
    func_005D1B20(D_006D9A60, 2, -1, 0);
    ((Work23BEA4 *)D_0023BEA4)->unk31C = (((Work23BEA4 *)D_0023BEA4)->unk31C + 1) & 0x1F;
}

/* Draws picture n + 5 of D_006D98F0 (0x20 square) and steps the work's unk31C. */
void func_005D20E0(u16 n) {
    SpriteAt at;

    at.unk0 = 5;
    at.unk4 = ((Work23BEA4 *)D_0023BEA4)->unk31C;
    at.w = 0x20;
    at.h = 0x20;
    at.unk6 = 0;
    func_005D1D50(&D_006D98F0[n + 5], &at, 1, 0xFF804000, 0);
    ((Work23BEA4 *)D_0023BEA4)->unk31C = (((Work23BEA4 *)D_0023BEA4)->unk31C + 1) & 0x1F;
}

/* A job: step 0 sets its matrix (0x30) to identity and goes on as step 1, bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree; step
   2 idles. */
void initialize_category_ten_work_matrix_then_service_state_one_model_update(u8 *j) {
    switch (j[4]) {
    case 0:
        j[4]++;
        flmatInit((f32 *)(j + 0x30));
    case 1:
        bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree(j);
        break;
    case 2:
        break;
    }
}

/* release_actor_model_resource_slot_candidate for the four players, then release_motion_family_zero_and_clear_global_flag_candidate. */
void func_005BFF40(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        release_actor_model_resource_slot_candidate(i, &D_00476DD0[i]);
    }
    release_motion_family_zero_and_clear_global_flag_candidate();
}

/* The first free slot of D_00360104's 16 (not in use, unk1198 clear): made type 10 and taken. */
void *claim_temporary_scene_object_record(void) {
    Pool11A0 *p = D_00360104[0];
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 0x10; i++, p++) {
        if (p->active == 0 && p->unk1198 == 0) {
            p->type = 10;
            p->unk1198 = 1;
            return p;
        }
    }
    return NULL;
}

/* Fills both byte lists with 0x88 and empties them, then copies n bytes from src into
   D_0070E510. */
void func_005BFFA0(void *src, s8 n) {
    memset(D_0070E510, 0x88, 0x20);
    memset(D_0070E4F0, 0x88, 0x20);
    D_0023BE84 = 0;
    D_0023BE80 = 0;
    memcpy(D_0070E510, src, n);
    D_0023BE84 = n;
}

/* func_001CFC50, then loads the picture named D_0070A7A0 as resource 0x4000 unless it is loaded
   already. */
void func_005CEB60(void) {
    void *buf;

    func_001CFC50();
    if (rescache_lookup_current(0x4000) == 0) {
        buf = (void *)D_00306590.unk4C;
        if (gfx_decode_image_dispatch(D_0070A7A0, buf, 1, 0) != 0) {
            rescache_alloc_load_variantA(0x4000, buf);
        }
    }
}

/* Whether bit 0 of the game state's byte 0x3E is set. */
s32 test_local_scene_acknowledgement_bit(void) {
    return (FIELD(&D_0048BF60, u8, 0x3E) & 1) != 0;
}
