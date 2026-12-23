/* BOTH GAMES | game > game flow > game setup > game_start.c */
/* Starting a game: the players from the boot information, the session's first reset and the scenario's data files. */

#include "common.h"
#include "world_state.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "shot.h"
#include "savedtarget.h"
#include "motion.h"
#include "model.h"
#include "relation.h"
#include "room.h"
#include "engine_starting_up_decls.h"
#include "game_game_flow_decls.h"
#include "shared_decls.h"
#include "menus_title_screen_decls.h"
#include "game_game_flow_game_setup_decls.h"
#include "game_start_externs.h"
#include "engine_not_sorted_yet_decls.h"

extern s8 gRandomByte;
#ifdef VERSION_F2
void Talk_ResetAll(void);
void Claim_ClearOwners(void);
extern u8 D_24AF3C[3];
#endif

/* Sets up the players from the table the menus filled in: their characters, costumes and NPC models, and which are
   NPCs.
   Both games. */
void Players_SetUpFromBootInfo(void) {
    Options *opt = &gOptions;
    GameState *g = &gGame;
    BootInfo *sel = &gBootInfo;
    DrawObjFull *o;
    s32 i;

#ifdef VERSION_F2
    /* File 2: the start flags are built here: offline, bit 2 for a scenario played without partners (who are
       then dropped); online, the menus' flags; bits 0 and 3 from the two extra yes/no choices. */
    gGame.unkC6 = 0;
    if (get_session_mode_byte() == 0) {
        g->unk62 = 1;
        if (Scenario_IsSpecial(sel->scenario) == 1) {
            g->unkC6 |= 4;
            sel->partnerCount = 0;
        }
    } else if (get_session_mode_byte() == 1) {
        g->unkC6 = sel->flags;
    }
    if (sel->extraChoice[0] != 0) {
        g->unkC6 |= 1;
    }
    if (sel->extraChoice[1] != 0) {
        g->unkC6 |= 8;
    }
    o = gPlayers;
#else
    if (get_session_mode_byte() == 0) {
        g->unk62 = 1;
    }
    o = gPlayers;
    g->unkC6 = sel->flags;
#endif
    opt->scenario = sel->scenario;
    for (i = 0; i < sel->playerCount; i++, o++) {
        o->character = sel->playerCharacter[i];
        o->costume = sel->playerCostume[i];
        o->npcModel = sel->playerModel[i];
        o->isNpc = 0;
    }
    for (i = 0; i < sel->partnerCount; i++, o++) {
        o->character = sel->partnerCharacter[i];
        o->costume = sel->partnerCostume[i];
        o->npcModel = sel->partnerModel[i];
        o->isNpc = 1;
    }
    gCharacterCount = sel->playerCount + sel->partnerCount;
    gGame.unkBF = gCharacterCount;
    g->difficulty = sel->difficulty;
    gRandomByte = random_number(3) & 3;
}

/* Starts a session by clearing everything first (Game_ClearAllSubsystems), then:
   File 1: sets up the players from the boot information (Players_SetUpFromBootInfo), sets gGame.unk36 and resets the
   claim owner arrays.
   File 2: sets up the players from the boot information too (Players_SetUpFromBootInfo), then Talk_ResetAll and
   Claim_ClearOwners, clears three bytes (D_24AF3C) and writes three values at addresses that have no
   name yet: the byte 0x4912D6 is set to 1, WorldState.speechPlayed to 0xFF, and the half-word 0x3137BA gets the byte at
   0x308073.
   File 2 only. */
#ifdef VERSION_F2
void Game_InitSession(void) {
    s32 i;

    Game_ClearAllSubsystems();
    Players_SetUpFromBootInfo();
    Talk_ResetAll();
    for (i = 2; i >= 0; i--) {
        D_24AF3C[i] = 0;
    }
    (*(u8 *)0x4912D6) = 1;
    gWorldState.speechPlayed = 0xFF;
    Claim_ClearOwners();
    (*(u16 *)0x3137BA) = (*(u8 *)0x308073);
}
#else
/* Starts a game session: clears every subsystem, resets three per-slot values and sets a few global flags. File 1
   only.
   File 1 only. */
void Game_InitSession(void) {
    Game_ClearAllSubsystems();
    Players_SetUpFromBootInfo();
    Talk_ResetTables();
    gGame.unk36 = 1;
    gWorldState.speechPlayed = 0xFF;
    D_0023BD84 = 0;
    D_0023BD85 = 0;
    initialize_claim_owner_arrays();
    is_session_submode_1_or_2();
}
#endif

/* Loads a scenario's data: sound bank, archive names, NPC set, enemy list, room script and single-player script.
   Both games. */
void Scenario_LoadData(void) {
    func_001AB970(gOptions.scenario);
    load_scenario_common_sound_bank_slot1(gOptions.scenario);
    load_scenario_env_archive(gOptions.scenario);
    load_scenario_movie_archive();
    decode_npc_set_file_to_spawns();
    Placement_LoadEnemyList();
    load_room_script();
    Records_ClearForScenario();
    if (disabled_feature_query_zero(0x58) == 0) {
        load_single_player_script();
    }
}
