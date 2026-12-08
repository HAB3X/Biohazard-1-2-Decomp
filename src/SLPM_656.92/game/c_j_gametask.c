// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

void set_palette_entry_opaque(s32 i);
void sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate(void);
static s8 *find_route_graph_node_list_by_signed_id_candidate(s8 from, s8 *tbl);

void func_005BA9D0(void);

void read_vblank_counter(void);
void load_voice_archive_slot(s32 player, u8 kind);
void initialize_scene_stream_stage_once_using_flag43fe_candidate(void);
void compact_resource_heap_around_two_resource_setup_stages_candidate(void);
void func_005BA810(void);
void load_actor_weapon_sound_bank_sync(DrawObjFull *obj);
void load_actor_voice_bank_slot4_plus(DrawObjFull *obj);
void func_001AFBB0(void);
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void);
void initialize_scenario_resource_records_tables_and_actor_grants_candidate(void);
void func_0067B2C0(void);
void Script_RunRoomRoutine1(void);
void cache_ten_localized_resource_strings_in_bounded_slots_candidate(void);
void load_scenario_message_binary(void);
void load_scenario_rtp_route_buffer(void);
void load_scenario_enemy_placement_epp(void);
void func_001D5200(void);
void clear_sixty_four_position_record_pool_candidate(void);
void func_0060DE80(void);

void initialize_scene_stream_stage_once_using_flag43fe_candidate(void);
void compact_resource_heap_around_two_resource_setup_stages_candidate(void);
void func_005BA810(void);
void func_005BA9D0(void);
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void);
void sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate(void);
void func_005BA9D0(void);

/* Returns the node list of the route graph entry with the given id, or NULL. */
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

