/* BOTH GAMES | game > game flow > room change > game_phase_playing.c */
/* Phase 2, playing: the frame of the game world, the play time and the game-over countdown. */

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

/* Clears the playing phase's screen work: the message queue, the vibration and the render callbacks.
   Both games. */
void GamePhase_LeavePlay(void) {
    close_status_menu();
    hide_virus_meter();
    clear_message_queue();
    stop_pad0_vibration();
    Job_UnregisterDrawFunctions();
}

/* Whether the map cannot be opened: never when the map state byte (0xC7) is set; otherwise it is blocked when
   gGame.ownCharOut or unkBD is set, bit 0 of unkB9 is set, or player 0 is in motion 0x43.
   Both games. */
s32 Map_IsBlocked(s32 unused) {
    if (FIELD(&gGame, u8, 0xC7) != 0) {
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

/* Runs one frame of the game world: script, players, enemies, collisions, camera, sound and screen work.
   Both games. */
void Game_UpdateFrame(void) {
    clear_room_queue_counts();
    EffectMovie_StartRequested();
    Script_Update();
    if (Msg_IsUp() != 0) {
        func_0034B260();
        return;
    }
    rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate();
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
    if (D_0023BB94 == 0) {
        Grid_BuildBlockedGrid();
        func_00602160();
        Attacks_UpdateInProgress();
        Claim_SendChanges();
        Player_SendItemChanges();
        ScenarioEnd_Countdown();
        func_0034B260();
    }
}

/* Whether a message is up (gGame.msgPlaying).
   Both games. */
s32 Msg_IsUp(void) {
    return gGame.msgPlaying;
}

/* Adds one frame (two on half rate) to the play time clock of hours, minutes, seconds and frames.
   Both games. */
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

/* Once a frame: when gGame.ownCharOut is set, fades the screen and the two sound streams out, counts 80 frames, then
   sets the scenario-ending flag (online it tells the others instead of setting our player's bit in unkB6); ownCharOut
   is set when our character collapses or is out. Both games.
   Both games. */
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
            gGame.unkA6 = 1;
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
