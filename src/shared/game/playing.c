/* State 2: playing. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"

extern u32 D_003064D0;          /* buttons pressed this frame */
extern u32 D_00306500;          /* buttons held */
extern DrawObjFull D_00476DD0[];
extern u16 D_0023BBA0;

s32 get_session_mode_byte(void);
void func_006AE930(void);
void reset_ui_aux_flags_and_callback(void);
void unregister_two_callback_render_functions_and_clear_pair_registration_slots_candidate(void);
void func_00341A70(void);
void Script_Update(void);
void func_0034B260(void);
void tick_registered_actor_collision_shapes_and_auxiliary_boundary_candidate(void);
void func_005A9D20(void);
void reset_and_transform_collision_points_for_eight_active_primary_actors_candidate(void);
void func_005ABB40(void);
void func_005ABB80(void);
void dispatch_active_callback_bank_zero_and_session_mode_extra_banks_candidate(void);
void update_resource_instance_list_and_conditional_followup_candidate(void);
void func_00551FF0(void);
void service_each_active_room_sound_record_callback_candidate(void);
void func_00602160(void);
void publish_changed_local_actor_action_payloads_once_per_service(void);
void advance_three_phase_control_gate_and_session_notification_candidate(void);
void clr_eft_work(void);
void func_001B9140(s32 a);
void set_scenario_primary_and_clear_three_subphases_and_timer_candidate(s8 state);
void invalidate_local_registry_ownership_and_route_release_notice(void);
void reload_current_scene_and_reinitialize_roster_actor_bindings_candidate(void);
void finalize_room_loading_and_recreate_actor_resource_instances_candidate(void);
void func_0034EBC0(void);
void func_0034F050(void);
void configure_stream_channel_level_ramp_candidate(s32 stream, s32 a, s32 frames);
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 cmd, u8 *data, s32 a, s32 size);

/* likely: yn_proxy_wk_load (low; automodellista near match, 1 of 15 words differ) */
void func_005CDAD0(void) {
    func_006AE930();
    reset_ui_aux_flags_and_callback();
    clear_resident_text_queue_work_only_candidate();
    stop_port_zero_controller_vibration_candidate();
    unregister_two_callback_render_functions_and_clear_pair_registration_slots_candidate();
}

/* Whether the map can't be opened now. */
s32 func_005CDB10(s32 unused) {
    if (FIELD(&D_0048BF60, u8, 0xC7) != 0) {
        return 0;
    }
    if (D_0048BF60.unkA7 != 0) {
        return 1;
    }
    if (D_0048BF60.unkBD != 0) {
        return 1;
    }
    if (D_0048BF60.unkB9 & 1) {
        return 1;
    }
    return D_00476DD0[0].unk54F == 0x43;
}

s32 read_signed_scenario_gameplay_gate_byte_four_bad_f8_candidate(void) {
    return D_0048BF60.unk28;
}

s32 read_signed_scenario_transition_gate_byte_four_bae76_candidate(void) {
    return D_0048BF60.unkA6;
}

/* The play time (frames at 60 a second, twice as fast with Options.unkC). */
void PlayTime_Count(void) {
    GameState *g = &D_0048BF60;
    u8 n;

    if (D_00306590.unkC != 0) {
        n = 2;
    } else {
        n = 1;
    }
    g->timeF += n;
    if (g->timeF >= 60) {
        g->timeF -= 60;
        g->timeS = (g->timeS + 1) % 60;
        if (g->timeS == 0) {
            g->timeM = (g->timeM + 1) % 60;
            if (g->timeM == 0) {
                g->timeH = (g->timeH + 1) % 100;
            }
        }
    }
}

/* A frame of the game. */
void service_scenario_gameplay_workers_with_signed_control_flag_and_late_phase_gate_candidate(void) {
    reset_room_entity_payload_and_owner_change_queue_counts();
    func_00341A70();
    Script_Update();
    if (read_signed_scenario_gameplay_gate_byte_four_bad_f8_candidate() != 0) {
        func_0034B260();
        return;
    }
    rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate();
    Players_Update();
    func_00651340();
    func_006897A0();
    tick_registered_actor_collision_shapes_and_auxiliary_boundary_candidate();
    func_005A9D20();
    func_00346810();
    func_00346900();
    func_00346990();
    postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate();
    func_00651660();
    reset_and_transform_collision_points_for_eight_active_primary_actors_candidate();
    func_005ABB40();
    func_005ABB80();
    tick_camera_override_modes_effect_tasks_duration_and_view_publication_candidate();
    dispatch_active_callback_bank_zero_and_session_mode_extra_banks_candidate();
    apply_model_style_override_and_advance_interaction_records_candidate();
    update_resource_instance_list_and_conditional_followup_candidate();
    func_00551FF0();
    func_005437C0();
    CpSnd_pause_on();
    run_four_active_large_callbacks();
    gameplay_ui_update_dispatch();
    service_each_active_room_sound_record_callback_candidate();
    Talk_Update();
    if (D_0023BB94 == 0) {
        RoomObj_BuildBlockedGrid();
        func_00602160();
        service_linked_contact_packets_dispatch_four_shapes_and_route_contact_events_candidate();
        service_room_entity_owner_changes_and_flush_queued_payloads();
        publish_changed_local_actor_action_payloads_once_per_service();
        advance_three_phase_control_gate_and_session_notification_candidate();
        func_0034B260();
    }
}

/* State 2: playing (or the map, while unkC4). */
#ifdef NON_MATCHING /* first draft; 207 instructions differ (original: 171) */
void GameState_Playing(void) {
    if (D_0048BF60.unkC4 != 0) {
        func_006AE420(4, D_0048BF60.unk1D);
        gameplay_ui_update_dispatch();
        if (FIELD(&D_0048BF60, u8, 0xC7) == 2) {
            func_005CDAD0();
            clr_eft_work();
            func_001B9140(3);
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xF);
            return;
        }
        goto map;
    }
    service_scenario_gameplay_workers_with_signed_control_flag_and_late_phase_gate_candidate();
    if (read_signed_scenario_gameplay_gate_byte_four_bad_f8_candidate() != 0) {
        invalidate_local_registry_ownership_and_route_release_notice();
        func_005CDAD0();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(4);
        return;
    }
    if (read_signed_scenario_transition_gate_byte_four_bae76_candidate() != 0) {
        func_005CDAD0();
        stop_three_stream_channels_in_status_three_candidate();
        flSndAllStop();
        route_session_operation_to_overlay_entry_810AC0_or_812B80();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
        return;
    }
    PlayTime_Count();
    D_0048BF60.unk18++;
    if (D_00306590.unk18 != 0) {
        func_006AE930();
        reset_ui_aux_flags_and_callback();
        D_0048BF60.unk2B = 1;
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(3);
        if (is_idle() == 0) {
            if (FIELD(&D_00306590, u8, 0xB7) != 0) {
                D_0048BF60.unk18 += 150;
            } else {
                D_0048BF60.unk18 += 360;
            }
        }
    }
    if (return_disabled_resident_feature_query_zero_candidate(0x52) != 0 && (D_00306500 & 0x100)) {
        D_0048BF60.unk29 = 1;
    }
    if (D_0048BF60.unk29 != 0) {
        D_0048BF60.unk2B = 1;
        D_0048BF60.unkA6 = 1;
        func_005CDAD0();
        route_session_operation_to_overlay_entry_810AC0_or_812B80();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
        return;
    }
map:
    if (get_session_mode_byte() != 1 && D_0023BB98 == 0) {
        if (FIELD(&D_0048BF60, u8, 0xC7) == 1) {
            D_0048BF60.unkC4 = 1;
        } else if (func_005CDB10(1) == 0) {
            if (D_003064D0 & 0x4000) {
                if (D_0048BF60.unkC4 != 0) {
                    func_006AE930();
                }
                D_0048BF60.unkC4 ^= 1;
            }
        } else {
            if (D_0048BF60.unkC4 != 0) {
                func_006AE930();
            }
            D_0048BF60.unkC4 = 0;
        }
    }
}
#endif

/* State 8: back in the room (after a movie, say). */
void func_005CDA50(void) {
    D_00306590.unk10[2] = 1;
    D_0048BF60.unk64 = 1;
    reload_current_scene_and_reinitialize_roster_actor_bindings_candidate();
    func_0034EBC0();
    D_002F88D0[0] = 0;
    finalize_room_loading_and_recreate_actor_resource_instances_candidate();
    D_0048BF60.unk64 = 0;
    func_00345480();
    func_0034F050();
    start_float_overlay_fall_with_session_shifted_duration_candidate(0x10, 0xFF000000);
    set_scenario_primary_and_clear_three_subphases_and_timer_candidate(2);
    AdxDelete__Fv();
    select_font_six_then_reset_text_render_workspace_and_register_draw_callback();
    D_00306590.unk10[2] = 0;
}

/* State 5. */
void finish_scenario_primary_five_cleanup_and_request_primary_seven_candidate(void) {
    GameState *g = &D_0048BF60;

    switch (D_0048BF60.step) {
    case 0:
        if (D_0048BF60.unk29 != 0) {
            D_0048BF60.unk29 = 0;
        }
        func_00341B20();
        g->step++;
    case 1:
        g->step++;
    case 2:
        AdxDelete__Fv();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(7);
        break;
    }
}

/* Once a frame: the game over count-down (state in unkAA, timer unkAB). */
void advance_three_phase_control_gate_and_session_notification_candidate(void) {
    u8 msg[6];
    u8 *g;

    if (D_0023BB98 != 0) {
        return;
    }
    g = (u8 *)&D_0048BF60;
    switch (FIELD(&D_0048BF60, s8, 0xAA)) {
    case 0:
        if (FIELD(g, s8, 0xA7) == 0) {
            break;
        }
        FIELD(g, s8, 0xAA)++;
    case 1:
        func_001BA7A0(5);
        configure_stream_channel_level_ramp_candidate(0, 0, 0xA);
        configure_stream_channel_level_ramp_candidate(VER(1, 0), 0, 0xA);
        FIELD(g, s8, 0xAA)++;
        FIELD(g, s8, 0xAB) = 0x50;
        break;
    case 2:
        if (--FIELD(g, s8, 0xAB) <= 0) {
            D_0048BF60.unkA6 = 1;
            if (is_session_submode_1_or_2() == 1) {
                msg[0] = 4;
                msg[1] = 6;
                msg[2] = 0;
                msg[3] = 0;
                msg[5] = 0;
                msg[4] = D_0048BF60.unk1D;
                func_001AF000(6, msg, 0, 4);
                return;
            }
            D_0048BF60.unkB6 |= 1 << D_0048BF60.unk1D;
        }
        break;
    }
}

/* Tells the others (message 1) our player's number and D_002F88B0's bytes 8 and 0xC and word
   0x10. */
void route_fixed_eight_byte_scenario_roster_state_message_candidate(void) {
    u8 msg[8];

    msg[0] = 1;
    msg[1] = 8;
    msg[2] = 0;
    msg[3] = 0;
    msg[4] = D_0048BF60.unk1D;
    msg[5] = D_002F88B0[8];
    msg[6] = D_002F88B0[0xC];
    msg[7] = FIELD(D_002F88B0, s16, 0x10);
    func_001AF000(6, msg, 0, 4);
}

/* When func_001AF0A0 says so: tells the others (message 0) the word D_0023BBA0. */
void route_scenario_rng_seed_reply_message_when_session_admitted_candidate(void) {
    u8 msg[8];

    if (func_001AF0A0() != 0) {
        msg[1] = 8;
        msg[0] = 0;
        msg[2] = 0;
        msg[3] = 0;
        msg[4] = 0;
        msg[5] = 0;
        msg[6] = D_0023BBA0;
        msg[7] = (D_0023BBA0 & 0xFF00) >> 8;
        func_001AF000(6, msg, 0, 4);
    }
}
