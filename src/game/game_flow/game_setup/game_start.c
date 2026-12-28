/* BOTH GAMES | game > game flow > game setup > game_start.c */
/* Starting a game: the characters from what the player chose in the menus, the session's first reset and the
   scenario's data files.
   Games: Both games.
   Versions: Japanese. */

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

/* Sets up the characters of a new game from what the player chose in the menus (gBootInfo): the scenario, the
   players' and then the computer-run partners' characters, costumes and models, the character count, the difficulty
   and a random number 0 to 2 (gRandomByte). Game_InitSession calls it as a game starts.
   Name: worked out from what it does.
   How the games differ: File 2 builds the game's start flags (gGame.unkC6, read by the rest of the game) here:
   offline, the mark 4 for a scenario played without partners (who are then dropped); online, the menus' flags; the
   marks 1 and 8 from the two extra yes/no choices. File 1 copies the menus' flags only.
   Games: Both games.
   Versions: Japanese. */
void Players_SetUpFromBootInfo(void) {
    Options *opt = &gOptions;
    GameState *g = &gGame;
    BootInfo *sel = &gBootInfo;
    DrawObjFull *o;
    s32 i;

#ifdef VERSION_F2
    /* File 2: the start flags are built here: offline, the mark 4 for a scenario played without partners (who are
       then dropped); online, the menus' flags; the marks 1 and 8 from the two extra yes/no choices. */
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

/* Starts a game session as a new game or a resumed one begins (GamePhase_Start, GamePhase_ScenarioIntro): clears
   every part of the game (Game_ClearAllSubsystems), sets the players up from the menus' choices, resets the talk
   tables and the list of who has claimed which item or place ("claim owners"), sets the game record's byte unk36 to
   1 (not known yet) and marks no speech played yet (gWorldState.speechPlayed 0xFF).
   Name: worked out from what it does.
   How the games differ: File 1 also clears two bytes (D_0023BD84 and D_0023BD85, not known yet) and asks
   is_session_submode_1_or_2 without using the answer. File 2 clears three bytes (D_24AF3C, not known yet), writes
   gGame.unk36 by its File 2 address, and copies the scenario number again from the menus' choices (gBootInfo's byte
   3) into gOptions.scenario, also by address.
   This copy is File 2's; File 1's copy follows.
   Games: File 2 only.
   Versions: Japanese. */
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
#elif defined(VERSION_F1_PAL)
extern u8 *gStartRoomsByPlayer[];
/* SLES_515.89: as File 1's, and then, in a game of the kind that is_session_submode_1_or_2 answers for, the scenario
   is taken from the start table of the game's mode (gStartRoomsByPlayer: four bytes for each player, the first is
   the scenario).
   Games: File 1 only.
   Versions: The PAL release only. */
void Game_InitSession(void) {
    s32 mode;
    u8 *ids;

    Game_ClearAllSubsystems();
    Players_SetUpFromBootInfo();
    Talk_ResetTables();
    D_0023BD84 = 0;
    gGame.unk36 = 1;
    D_0023BD85 = 0;
    mode = gGame.unk20[gGame.unk27];
    D_0048AEA4[0] = 0xFF;
    initialize_claim_owner_arrays();
    if (get_session_mode_byte() != 0 && is_session_submode_1_or_2() != 0) {
        get_session_mode_byte();
        ids = gStartRoomsByPlayer[mode];
        ids += gGame.playerNo * 4;
        gOptions.scenario = *ids;
    }
}
#else
/* File 1's copy: starts a game session as the opening above says (File 1 also clears D_0023BD84 and D_0023BD85).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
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

/* Loads a scenario's data as it starts or a saved game resumes (GamePhase_Start, GamePhase_ScenarioIntro): first
   func_001AB970 (not named yet) with the scenario number, then the sound bank, the scenario's archives, the partners'
   (NPC) set, the enemy list and the room script; it clears the records and loads the single-player script. The script
   load sits behind a feature check (number 0x58) that is switched off in the released game
   (disabled_feature_query_zero always answers 0), so the script always loads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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
