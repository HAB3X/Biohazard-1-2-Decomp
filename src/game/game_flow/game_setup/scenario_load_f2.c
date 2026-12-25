// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > game flow > game setup > scenario_load_f2.c */
/* File 2's Scenario_LoadAllResources (File 1's is in game_setup.c): loads what a scenario needs before it starts.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "game_setup.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "vu0.h"
#include "gamedecl.h"
#include "game_rooms_objects_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "game_game_flow_game_setup_f2_decls.h"

void WeaponSound_LoadBank(DrawObjFull *o);
void load_character_voice_bank(DrawObjFull *o);

/* Loads everything a scenario needs while the loading screen shows: the players' weapon sounds and voices, models and
   motions, the item and room-object placements, the scenario's enemy, route, script and message files, the cockpit
   pictures (after freeing the two pieces filed under 0x2600) and its door records. Last it asks for each player's
   voice: the voice of its character, or character 6's for a player using partner model 0x5B (a model that speaks with
   that character's voice), and one more request, voice slot 4 for character 8. File 1's copy is in game_setup.c.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Scenario_LoadAllResources(void) {
    s32 i;
    s32 model;
    DrawObjFull *obj;

    gOptions.unk10[2] = 2;
    read_vblank_counter();
    set_background_colour(0);
    Loading_ShowStatusOnce();
    for (obj = gPlayers, i = 0; i < (s32)gCharacterCount; i++, obj++) {
        obj->kind = i;
    }
    Effects_LoadTextureLists();
    Scenario_LoadCharacterModels();
    for (obj = gPlayers, i = 0; i < (s32)gCharacterCount; i++, obj++) {
        WeaponSound_LoadBank(obj);
        load_character_voice_bank(obj);
    }
    Players_AssignPads();
    Players_ResetAllProgress();
    Item_ReloadRoom();
    Grid_LoadPlacementsF2();
    decode_npc_set_file_to_spawns();
    Placement_LoadEnemyList();
    load_room_script();
    Script_RunRoomRoutine1();
    load_single_player_script();
    Prompt_CachePromptStrings();
    load_scenario_message_binary();
    load_scenario_rtp_route_buffer();
    load_scenario_enemy_placement_epp();
    release_assets_by_key_range(0x2600, 2);
    load_cockpit_pictures();
    flCompact();
    load_screen_data_packs();
    load_door_records_f2();
    clear_position_records_f2();
    for (obj = gPlayers, i = 0; i < (s32)gCharacterCount; i++, obj++) {
        model = obj->npcModel;
        if (model != 0) {
            if ((u16)model == 0x5B) {
                request_voice_member(i, 6);
            } else {
                request_voice_member(i, obj->character);
            }
        } else {
            request_voice_member(i, obj->character);
        }
    }
    request_voice_member(4, 8);
    read_vblank_counter();
    gOptions.unk10[2] = 0;
    gOptions.unk3E = 0;
}
