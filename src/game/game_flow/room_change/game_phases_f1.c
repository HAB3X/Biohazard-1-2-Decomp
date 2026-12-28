/* FILE 1 ONLY | game > game flow > room change > game_phases_f1.c */
/* File 1's game phases for coming back to the room (8) and leaving the game (15).
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "game.h"
#include "item.h"
#include "options.h"
#include "enemy.h"
#include "gamedecl.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "talkcond.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "savedtarget.h"
#include "job.h"
#include "camera.h"
#include "src/game/game_flow/room_change/game_phases.h"
#ifdef VERSION_F1_PAL
#include "boot_info.h"

extern BootInfo gBootInfoRecord;    /* gBootInfo, which gamedecl.h declares as bytes, as the record it is */
#endif
#include "menus_character_select_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "game_game_flow_room_change_f1_decls.h"

s32 load_item_message_text_table(u8 *buf);

/* Phase 8, back in the room (after a movie or a load): it reloads the room, puts the saved state back, finishes
   loading, sets the camera up, fades in from black over 16 sixtieths of a second (about a quarter of a second) and
   goes on to the playing phase (2). GameTask_RunPhase runs it, once, when the game is in phase 8.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GamePhase_ReturnToRoom(void) {
#ifdef VERSION_F1_PAL
    DrawObjFull *o;
    s32 i;
    BootInfo *slot;     /* match: the record's address plus i, in a local declared before the scenario */
    s32 scenario;
#endif
    gOptions.unk10[2] = 1;
    gGame.unk64 = 1;
    Room_ReloadResources();
#ifndef VERSION_F1_US
    restore_saved_world();
    D_002F88D0[0] = 0;
#endif
    Room_FinishLoading();
    gGame.unk64 = 0;
    Camera_SetDefaults();
#ifndef VERSION_F1_US
    SuspendedGame_Restore();
#endif
    LevelFade_FromColour(0x10, 0xFF000000);
    GamePhase_Enter(GAME_PHASE_PLAYING);
    Ingame_StartDrawing();
    select_font6_reset_text_workspace();
    gOptions.unk10[2] = 0;
#ifdef VERSION_F1_PAL
    /* SLES_515.89 then notes who is playing in the boot info, as File 2's resume phase does. */
    gBootInfoRecord.playerCount = 1;
    gBootInfoRecord.difficulty = gGame.difficulty;
    scenario = gOptions.scenario;
    gBootInfoRecord.scenario = scenario;
    gBootInfoRecord.playerCharacter[0] = gPlayers[0].character;
    gBootInfoRecord.playerCostume[0] = gPlayers[0].costume;
    gBootInfoRecord.playerModel[0] = gPlayers[0].npcModel;
    o = gPlayers;
    o++;
    for (i = 1; i < 4; i++, o++) {
        slot = (BootInfo *)((u8 *)&gBootInfoRecord + i);
        slot->partnerCharacter[0] = o->character;
        slot->partnerCostume[0] = o->costume;
        gBootInfoRecord.partnerModel[i] = o->npcModel;
    }
    gBootInfoRecord.partnerCount = (u8)gGame.unkBF - 1;
    gBootInfoRecord.file = func_0034B080(scenario);
    gOptions.unkB = 1;
#endif
}

/* Loads the item message lists and then the map file into the game's main memory area for loaded files, one after the
   other; each starts at the next place in memory whose number divides by 64 (the loader needs that).
   GamePhase_LeaveGame calls it before the network screens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Game_LoadItemMessagesAndMap(void) {
    u8 *buf = gMainLoadBuffer[0];

    buf = (u8 *)(((s32)buf + load_item_message_event_list((u32)buf) + 0x3F) & -0x40);
    buf = (u8 *)(((s32)buf + load_item_message_text_table(buf) + 0x3F) & -0x40);
    D_00306648[0] = buf;
    Map_LoadFile(buf);
}

/* Phase 15, leaving the game after a scenario: it stops the fades, clears the screen and the game's tasks; online it
   loads the item messages and the map and goes to the network screens, offline it frees the front end's work and
   goes to the front end. GameTask_RunPhase runs it, and go_to_network_screens starts it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GamePhase_LeaveGame(void) {
#ifdef VERSION_F1_PAL
    /* SLES_515.89 first counts the phase's timer down (from 2 when it is over 3). */
    if (gGame.timer > 0) {
        if (gGame.timer > 3) {
            gGame.timer = 2;
        }
        gGame.timer--;
        return;
    }
    gOptions.unkB = 0;
#endif
    clear_session_byte_3243CD();
    LevelFade_Stop();
    Fade_ResetAll();
    Backdrop_Init(0);
    Letterbox_Start(1, 1);
    GameTask_Cleanup();
#ifdef VERSION_F1_PAL
    /* SLES_515.89 has no online play. */
    clr_shell_work();
    go_to_front_end();
#else
    if (gOptions.online == 1) {
        Game_LoadItemMessagesAndMap();
        release_scene_caches_variant();
        go_to_network_screens_second_task();
    } else {
        clr_shell_work();
        go_to_front_end();
    }
#endif
}
