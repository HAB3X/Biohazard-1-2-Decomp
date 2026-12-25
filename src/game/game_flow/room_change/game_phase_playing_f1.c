/* FILE 1 ONLY | game > game flow > room change > game_phase_playing_f1.c */
/* File 1's phase 2 (play) and its scenario-ending test.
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

extern u32 gCtrl;          /* buttons pressed this frame */
extern u32 D_00306500;          /* buttons held */
s32 Game_IsScenarioEnding(void);

#ifdef NON_MATCHING /* not matching: 207 instructions differ (original: 171) */
/* Phase 2, play: runs once a frame while you play (GameTask_RunPhase). It runs one frame of the game world and
   counts the play time, or, while the map is open, only the map. It leaves for a message (cutscene, phase 4), a door
   to the next room (3), the end of the scenario (12) or leaving the game from the map (15) when one is asked for.
   Code note: an unfinished draft that does not yet rebuild the original exactly, so the game uses the original's
   code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GamePhase_Playing(void) {
    /* While the map is open only the map runs; the map request byte (gGame byte 0xC7) set to 2 leaves the game from
       the map. */
    if (gGame.mapOpen != 0) {
        func_006AE420(4, gGame.playerNo);
        gameplay_ui_update_dispatch();
        if (FIELD(&gGame, u8, 0xC7) == 2) {
            GamePhase_LeavePlay();
            clear_frame_callbacks();
            Frame_RunSystemFrames(3);
            GamePhase_Enter(GAME_PHASE_LEAVE_GAME);
            return;
        }
        goto map;
    }
    /* One frame of the game world, then whatever it asked for. */
    Game_UpdateFrame();
    if (Msg_IsUp() != 0) {
        invalidate_local_registry_ownership();
        GamePhase_LeavePlay();
        GamePhase_Enter(GAME_PHASE_PLAY_MESSAGE);
        return;
    }
    if (Game_IsScenarioEnding() != 0) {
        GamePhase_LeavePlay();
        stop_three_stream_channels();
        flSndAllStop();
        route_session_op_810AC0_or_812B80();
        GamePhase_Enter(GAME_PHASE_SCENARIO_END);
        return;
    }
    /* Count the play time. A room change asked for by a door (gOptions.unk18 set) starts phase 3; online it also adds
       150 frames (5 seconds at 30 a second) to the play time when gOptions byte 0xB7 is set (not known yet), else 360
       (12 seconds). The code does not show why the time jumps. */
    PlayTime_Count();
    gGame.playFrames++;
    if (gOptions.unk18 != 0) {
        close_status_menu();
        hide_virus_meter();
        gGame.unk2B = 1;
        GamePhase_Enter(GAME_PHASE_CHANGE_ROOM);
        if (is_session_offline() == 0) {
            if (FIELD(&gOptions, u8, 0xB7) != 0) {
                gGame.playFrames += 150;
            } else {
                gGame.playFrames += 360;
            }
        }
    }
    /* End the scenario now when asked (gGame.unk29, the "end the scenario" request). A debug switch would also ask it
       with game bit 0x100 held, but its feature check (0x52) is off in the released game: disabled_feature_query_zero
       always answers 0. */
    if (disabled_feature_query_zero(0x52) != 0 && (D_00306500 & 0x100)) {
        gGame.unk29 = 1;
    }
    if (gGame.unk29 != 0) {
        gGame.unk2B = 1;
        gGame.unkA6 = 1;
        GamePhase_LeavePlay();
        route_session_op_810AC0_or_812B80();
        GamePhase_Enter(GAME_PHASE_SCENARIO_END);
        return;
    }
map:
    /* Offline: open or shut the map with the map button (game bit 0x4000), unless Map_IsBlocked says no; a map
       request of 1 (gGame byte 0xC7) opens it. */
    if (get_session_mode_byte() != 1 && D_0023BB98 == 0) {
        if (FIELD(&gGame, u8, 0xC7) == 1) {
            gGame.mapOpen = 1;
        } else if (Map_IsBlocked(1) == 0) {
            if (gCtrl & 0x4000) {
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
}
#endif

/* Says whether the scenario is ending: the game record's "scenario is ending" mark (gGame.unkA6), set when our
   character is out (ScenarioEnd_Countdown) or the players asked to end it. GamePhase_Playing checks it each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Game_IsScenarioEnding(void) {
    return gGame.unkA6;
}
