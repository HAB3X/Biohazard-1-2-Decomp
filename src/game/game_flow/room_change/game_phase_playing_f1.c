/* FILE 1 ONLY | game > game flow > room change > game_phase_playing_f1.c */
/* File 1's phase 2, play: the frame that runs while you play, and the test of whether the scenario is ending. File 2's
   copy is ../play_phase_f2.c.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "talkcond.h"
#include "item.h"
#include "effect.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "engine_starting_up_decls.h"
#include "game_game_flow_room_change_f1_decls.h"
#include "game_phase_playing_f1_decls.h"

/* Phase 2, play: runs once a frame while you play (GameTask_RunPhase). It runs one frame of the game world and
   counts the play time, or, while the map is open, only the map. It leaves for a message (cutscene, phase 4), a door
   to the next room (3), the end of the scenario (12) or leaving the game from the map (15) when one is asked for.
   Step map:
     1. Map open: run only the map; gGame.mapRequest 2 leaves the game (phase 15). Then step 6.
     2. One frame of the game world. A message that came up starts phase 4; a scenario that is ending starts 12.
     3. Count the play time.
     4. A door was taken (gOptions.doorTaken): start phase 3. Online, playFrames also jumps ahead by 150 frames
        (5 seconds at 30 a second) when the files come from the hard disk, else by 360 (12 seconds).
     5. Feature 0x52 with button 0x100 held, or gGame.endScenario set: end the scenario now (phase 12).
     6. Offline only: open or shut the map on its button (0x4000), unless Map_IsBlocked says no; gGame.mapRequest 1
        keeps it open.
   Code note (match): the three ways out to another phase are written once, after the map step, and reached by goto;
   written where they happen, the function comes out six instructions shorter.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GamePhase_Playing(void) {
#ifdef VERSION_F1_US_V2_00
    /* SLUS_207.65 v2.00 asks setting 0x54 first, and closes the map when it is set. */
    if (disabled_feature_query_zero(0x54) != 0) {
        goto no_map;
    }
#endif
    /* 1. While the map is open only the map runs. */
    if (gGame.mapOpen != 0) {
        Menu_Open(4, gGame.playerNo);
        gameplay_ui_update_dispatch();
        if (gGame.mapRequest == 2) {
            GamePhase_LeavePlay();
            clear_frame_callbacks();
            Frame_RunSystemFrames(3);
            GamePhase_Enter(GAME_PHASE_LEAVE_GAME);
            return;
        }
        goto map;
    }
#ifdef VERSION_F1_US_V2_00
    goto play;
no_map:
    gGame.mapOpen = 0;
play:
#endif
    /* 2. One frame of the game world, then whatever it asked for. */
    Game_UpdateFrame();
    if (Msg_IsUp() != 0) {
        goto play_message;
    }
    if (Game_IsScenarioEnding() != 0) {
        goto scenario_end;
    }
    /* 3. Count the play time. */
    PlayTime_Count();
    gGame.playFrames++;
    /* 4. A door: change room. */
    if (gOptions.doorTaken != 0) {
        close_status_menu();
        hide_virus_meter();
        gGame.charactersSetUp = 1;
        GamePhase_Enter(GAME_PHASE_CHANGE_ROOM);
        if (is_session_offline() == 0) {
            if (gOptions.filesFromHdd != 0) {
                gGame.playFrames += 150;
            } else {
                gGame.playFrames += 360;
            }
        }
    }
    /* 5. Asked to end the scenario now. */
    if (disabled_feature_query_zero(0x52) != 0 && (D_00306500[0] & 0x100)) {
        gGame.endScenario = 1;
    }
    if (gGame.endScenario != 0) {
        goto end_now;
    }
map:
#ifdef VERSION_F1_US_V2_00
    if (disabled_feature_query_zero(0x54) != 0) {
        return;
    }
#endif
    /* 6. Offline: open or shut the map. */
    if (get_session_mode_byte() != 1 && D_0023BB98 == 0) {
        if (gGame.mapRequest == 1) {
            gGame.mapOpen = 1;
        } else if (Map_IsBlocked(1) == 0) {
            if (gCtrl[0] & 0x4000) {
                if (gGame.mapOpen != 0) {
                    close_status_menu();
                }
                gGame.mapOpen ^= 1;
            }
        } else {
            if (gGame.mapOpen != 0) {
                close_status_menu();
            }
            gGame.mapOpen = 0;
        }
    }
    return;
end_now:
    /* From step 5: the scenario ends now. */
    gGame.charactersSetUp = 1;
    gGame.scenarioEnding = 1;
    GamePhase_LeavePlay();
#ifndef VERSION_F1_US
    route_session_op_810AC0_or_812B80();
#endif
    GamePhase_Enter(GAME_PHASE_SCENARIO_END);
    return;
play_message:
    /* From step 2: a message (cutscene) came up. */
    invalidate_local_registry_ownership();
    GamePhase_LeavePlay();
    GamePhase_Enter(GAME_PHASE_PLAY_MESSAGE);
    return;
scenario_end:
    /* From step 2: the scenario is ending; stop the music and sounds first. */
    GamePhase_LeavePlay();
    stop_three_stream_channels();
    flSndAllStop();
#ifndef VERSION_F1_US
    route_session_op_810AC0_or_812B80();
#endif
    GamePhase_Enter(GAME_PHASE_SCENARIO_END);
}

/* Says whether the scenario is ending: the game record's "scenario is ending" mark (gGame.scenarioEnding), set when our
   character is out (ScenarioEnd_Countdown) or the players asked to end it. GamePhase_Playing checks it each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Game_IsScenarioEnding(void) {
    return gGame.scenarioEnding;
}
