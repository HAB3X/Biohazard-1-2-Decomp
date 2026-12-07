// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

extern s32 D_0023BE98;
extern u32 D_0023BE14;
extern DrawObjFull D_00476DD0[];
void set_rgb_palette_entry_and_publish_opaque_color(s32 i);
void sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate(void);
static s8 *find_route_graph_node_list_by_signed_id_candidate(s8 from, s8 *tbl);
void func_001B69A0();
void set_session_byte_3243CD(void);
void reset_pools_initialize_roster_and_session_actor_flags_candidate(void);
void prepare_current_scenario_resource_subsystems_candidate(void);
void func_005BA9D0(void);
void func_0034E9E0(void);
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
void func_0063F970(DrawObjFull *obj);
void set_scenario_primary_and_clear_three_subphases_and_timer_candidate(s8 state);
void initialize_scene_stream_stage_once_using_flag43fe_candidate(void);
void compact_resource_heap_around_two_resource_setup_stages_candidate(void);
void func_005BA810(void);
void func_005BA9D0(void);
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void);
void sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate(void);
void func_005BA9D0(void);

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

void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void) {
    u32 i;

    for (i = 0; i < D_0023BE14; i++) {
        func_0063F970(&D_00476DD0[i]);
    }
}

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
        if (D_002F88B0[0x22] != 0) {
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
