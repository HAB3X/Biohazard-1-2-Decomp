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
    gOptions.unk10[2] = 1;
    gGame.unk64 = 1;
    Room_ReloadResources();
    restore_saved_world();
    D_002F88D0[0] = 0;
    Room_FinishLoading();
    gGame.unk64 = 0;
    Camera_SetDefaults();
    SuspendedGame_Restore();
    LevelFade_FromColour(0x10, 0xFF000000);
    GamePhase_Enter(GAME_PHASE_PLAYING);
    Ingame_StartDrawing();
    select_font6_reset_text_workspace();
    gOptions.unk10[2] = 0;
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
    clear_session_byte_3243CD();
    LevelFade_Stop();
    Fade_ResetAll();
    Backdrop_Init(0);
    Letterbox_Start(1, 1);
    GameTask_Cleanup();
    if (gOptions.online == 1) {
        Game_LoadItemMessagesAndMap();
        release_scene_caches_variant();
        go_to_network_screens_second_task();
    } else {
        clr_shell_work();
        go_to_front_end();
    }
}
