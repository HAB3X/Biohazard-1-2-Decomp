/* BOTH GAMES | game > game flow > room change > game_phase_playing.c */
/* Phase 2, play: one frame of the game world, the play time clock, the map check and the countdown when our
   character is out.
   Games: Both games.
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
#include "actor_step.h"
#include "hit_shapes.h"
#include "room_change_decls.h"
#include "engine_maths_decls.h"
#include "engine_models_and_animation_decls.h"
#include "game_game_flow_decls.h"
#include "game_rooms_decls.h"
#include "game_game_flow_room_change_decls.h"

void Script_Update(void);
void ScenarioEnd_Countdown(void);

/* Tidies the screen as play stops for another phase (GamePhase_Playing calls it): closes the status menu, hides the
   virus meter, empties the message queue, stops the controller vibration and removes the jobs' draw functions.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GamePhase_LeavePlay(void) {
    close_status_menu();
    hide_virus_meter();
    clear_message_queue();
    stop_pad0_vibration();
    Job_UnregisterDrawFunctions();
}

/* Says whether the map can be opened now: 1 when it is blocked, 0 when it can open. The game record (gGame) holds the
   marks it reads. It is never blocked while its map request byte (0xC7) is set (1: open the map; 2: leave the game
   from it; GamePhase_Playing reads it). Otherwise it is blocked when our character is out (ownCharOut), when unkBD
   is set (not known yet), when unkB9 has its "map can't be opened" mark (the value 1), or when player 0 is in motion
   kind 0x43 (not named yet). The play phase calls it when the map button is pressed; when it answers 1, nothing opens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Map_IsBlocked(s32 unused) {
    if (gGame.mapRequest != 0) {
        return 0;
    }
    if (gGame.ownCharOut != 0) {
        return 1;
    }
    if (gGame.unkBD != 0) {
        return 1;
    }
    if (gGame.unkB9 & 1) {
        return 1;
    }
    return gPlayers[0].motionKind == 0x43;
}

/* Runs one frame of the game world while you play (GamePhase_Playing, GamePhase_PlayMessage): the room script, then
   every character, enemy, item, effect, sound and screen part moves on by one frame. While a message (cutscene) is
   up only the script and the scoring-event check (func_0034B260) run.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Game_UpdateFrame(void) {
    clear_room_queue_counts();
    EffectMovie_StartRequested();
    /* The room script first; while a message is up nothing else moves. */
    Script_Update();
    if (Msg_IsUp() != 0) {
        func_0034B260();
        return;
    }
    /* Every character and enemy moves, then is posed, then checks what it touches. */
    Rel_UpdateAll();
    Players_Update();
    Npcs_RunFrame();
    Enemy_UpdateAll();
    Actors_UpdatePushing();
    Characters_StepMoveAll();
    Players_PoseSkeletons();
    Npcs_PoseSkeletons();
    Enemies_PoseSkeletons();
    Players_AfterUpdate();
    Actors_UpdateInOurRoom();
    update_active_player_contacts();
    Npcs_UpdateContacts();
    Enemies_UpdateContacts();
    /* Then the camera, jobs, doors, items, effects, screen parts, sounds and talk. */
    RoomCamera_UpdateOverride();
    run_active_jobs();
    Room_UpdateDoorsAndSwitches();
    Items_UpdateAll();
    func_00551FF0();
    func_005437C0();
    Effect_UpdateAll();
    run_four_active_large_callbacks();
    gameplay_ui_update_dispatch();
    service_active_room_sounds();
    Talk_Update();
    /* Unless the debug setting D_0023BB94 is set (it sits beside the "debug checks" setting D_0023BB98): the
       blocked-cell grid, attacks, what changes go online, the game-over countdown and the scoring-event check. */
    if (D_0023BB94 == 0) {
        Grid_BuildBlockedGrid();
        Play_DoNothingEachFrame();
        Attacks_UpdateInProgress();
        Mark_SendChanges();
        Player_SendItemChanges();
        ScenarioEnd_Countdown();
        func_0034B260();
    }
}

/* Says whether a message (cutscene) is up: gGame.msgPlaying, not 0 while one plays. Game_UpdateFrame and the play
   phase check it each frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Msg_IsUp(void) {
    return gGame.msgPlaying;
}

/* Moves the play time clock (hours, minutes, seconds and 60ths of a second) on by one frame: 2 at half rate (30
   frames a second, normal play), else 1. Hours wrap at 100. The play phase calls it once a frame; the results show
   the time.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void PlayTime_Count(void) {
    GameState *g = &gGame;
    u8 n;

    if (gOptions.halfRate != 0) {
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

/* Ends the scenario for us when our character is out (gGame.ownCharOut, set when it collapses or is gone): the
   screen and the two sound streams fade out, and 80 frames (about 2.7 seconds at 30 a second) later the
   game record's "scenario is ending" mark (gGame.scenarioEnding) is set. In a running game (session sub-mode 1 or 2) it
   then tells the others (a session message of kind 4, "my character is out", with our player number); otherwise it sets
   our player's mark in gGame.unkB6. Game_UpdateFrame runs it once a frame. It does nothing while the debug setting
   D_0023BB98 ("debug checks") is set.
   Steps (the step is the game record's byte 0xAA): 0 wait for ownCharOut (the record's byte 0xA7) and run on into 1;
   1 start the fade; 2 count the record's byte 0xAB down from 80.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void ScenarioEnd_Countdown(void) {
    u8 msg[6];
    u8 *g;

    if (D_0023BB98 != 0) {
        return;
    }
    g = (u8 *)&gGame;
    switch (FIELD(&gGame, s8, 0xAA)) {
    case 0:
        if (FIELD(g, s8, 0xA7) == 0) {
            break;
        }
        FIELD(g, s8, 0xAA)++;
    case 1:
        AreaFade_Start(5);
        configure_stream_channel_level_ramp(0, 0, 0xA);
        configure_stream_channel_level_ramp(VER(1, 0), 0, 0xA);
        FIELD(g, s8, 0xAA)++;
        FIELD(g, s8, 0xAB) = 0x50;
        break;
    case 2:
        if (--FIELD(g, s8, 0xAB) <= 0) {
            gGame.scenarioEnding = 1;
            if (is_session_submode_1_or_2() == 1) {
                msg[0] = 4;
                msg[1] = 6;
                msg[2] = 0;
                msg[3] = 0;
                msg[5] = 0;
                msg[4] = gGame.playerNo;
                Session_SendMessage(6, msg, 0, 4);
                return;
            }
            gGame.unkB6 |= 1 << gGame.playerNo;
        }
        break;
    }
}
