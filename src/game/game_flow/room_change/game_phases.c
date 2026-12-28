/* BOTH GAMES | game > game flow > room change > game_phases.c */
/* The game phases that wait or change room: 3 (through a door to the next room), 5 and 7 (the start of an online
   game), 6 (waiting for a request to leave), and the room reload after a message. game_task.c lists every phase.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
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
#include "savedtarget.h"
#include "job.h"
#include "camera.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "game_phases_decls.h"


/* Loads the current room again after a message (cutscene) has played in it (GamePhase_PlayMessage): it clears the
   room's working data, then loads its models and pictures, its characters and its camera, with the "loading" mark of
   the options record (gOptions.unk10[2]) set while it runs. The player sees the room come back as it was.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Room_Reload(void) {
    gOptions.unk10[2] = 1;
    Room_ClearWork();
    gOptions.roomVariant = gWorldState.roomVariant[gOptions.room];
    Room_ReloadResources();
    Room_FinishLoading();
    Camera_SetDefaults();
    flCompact();
    gOptions.unk10[2] = 0;
}

/* Phase 5, before an online game starts: clears the "end the scenario" request (gGame.endScenario), opens the message
   screen, starts the in-game drawing
   and goes straight on to phase 7 (the wait for the other players). Its steps 0 to 2 run on into each other in one
   frame. GameTask_RunPhase runs it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GamePhase_BeforeOnlineWait(void) {
    GameState *g = &gGame;

    switch (gGame.step) {
    case 0:
        if (gGame.endScenario != 0) {
            gGame.endScenario = 0;
        }
        MessageScreen_Start();
        g->step++;
    case 1:
        g->step++;
    case 2:
        Ingame_StartDrawing();
        GamePhase_Enter(GAME_PHASE_WAIT_FOR_ONLINE_PLAYERS);
        break;
    }
}

/* Tells the other players who we are as an online game starts: message 1 (8 bytes) with our player number and our
   character, costume and model. GamePhase_WaitForOnlinePlayers sends it, and again about once a second (every 32
   frames) until every player is known.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void OnlineStart_SendPlayerInfo(void) {
    u8 msg[8];

    msg[0] = 1;
    msg[1] = 8;
    msg[2] = 0;
    msg[3] = 0;
    msg[4] = gGame.playerNo;
    msg[5] = gBootInfo.playerCharacter[0];
    msg[6] = gBootInfo.playerCostume[0];
    msg[7] = gBootInfo.playerModel[0];
    Session_SendMessage(6, msg, 0, 4);
}

/* Sends the other players the game's random seed (message 0, its two low bytes), so every console has the same seed.
   Only when the session is up; GamePhase_WaitForOnlinePlayers calls it once.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void OnlineStart_SendRandomSeed(void) {
    u8 msg[8];

    if (is_session_up() != 0) {
        msg[1] = 8;
        msg[0] = 0;
        msg[2] = 0;
        msg[3] = 0;
        msg[4] = 0;
        msg[5] = 0;
        msg[6] = gRandomSeed;
        msg[7] = (gRandomSeed & 0xFF00) >> 8;
        Session_SendMessage(6, msg, 0, 4);
    }
}

/* Phase 7, the start of an online game: the player waits while the consoles find each other. Runs once a frame from
   GameTask_RunPhase.
   Step map (the step lives in gGame.step):
   0 start finding the other consoles (func_822300, an online-library function not named yet);
   1 wait until func_822330 (another, not named yet) says it is ready, then clear the list of the players'
     characters (three bytes for each player, set to 0xFF, none) and the timer;
   2 wait until refresh_joined_player_flags names who has joined;
   3 send our player info;
   4 wait until every player's info has come, sending ours again every 32 frames (about a second);
   5 send the random seed;
   6 wait until the game record's second step counter (gGame.step2) is set; this function never sets it, other code
     does;
   7 keep the players for the game, run 3 frames and go on to phase 14 (the scenario's opening).
   From step 2 to 6 a timer runs: after 3600 frames (2 minutes at 30 a second), or on a session error (the byte
   D_0048C029 below 0), the game ends the session and goes to phase 12 (the scenario's end). You
   see the waiting screen until everyone is in, or the game gives up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GamePhase_WaitForOnlinePlayers(void) {
    GameState *g;
    s8 *p;
    s32 i;
    s32 j;
    s32 r;
    GameState *q;

    D_0023BEA0 = &gGame;
    g = D_0023BEA0;
    p = &g->step;
    switch (*p) {
    case 0:
        func_822300();
        D_0023BEA0->step++;
        D_0023BEA0->step2 = 0;
        break;
    case 1:
        if (func_822330() != 0) {
            D_0023BE9C = 0;
            D_0023BEA0->step++;
            D_0023BEA0->unkB6 = 0;
            *(u8 *)&D_0023BEA0->unk62 = 0xFF;
            for (i = 0; i < 4; i++) {
                for (j = 2; j >= 0; j--) {
                    gPeerCharacters[i * 3 + j] = 0xFF;
                }
            }
        }
        break;
    case 2:
        *(u8 *)&D_0023BEA0->unk62 = refresh_joined_player_flags();
        if (*(u8 *)&D_0023BEA0->unk62 != 0) {
            D_0023BEA0->step++;
        }
        break;
    case 3:
        (*p)++;
        OnlineStart_SendPlayerInfo();
        select_font6_reset_text_workspace();
        break;
    case 4:
        r = count_nonempty_peer_roster_slots();
        q = D_0023BEA0;
        if (r == *(u8 *)&q->unk62) {
            q->step++;
        } else {
            q->unkA++;
            if ((D_0023BEA0->unkA & 0x1F) == 0) {
                OnlineStart_SendPlayerInfo();
            }
        }
        break;
    case 5:
        OnlineStart_SendRandomSeed();
        D_0023BEA0->step++;
        break;
    case 6:
        if (g->step2 != 0) {
            (*p)++;
        }
        break;
    case 7:
        save_players_to_boot_info(*(u8 *)&g->unk62);
        Frame_RunSystemFrames(3);
        GamePhase_Enter(GAME_PHASE_SCENARIO_INTRO);
        break;
    }
    /* The 2-minute time limit (3600 frames at 30 a second) while the players are found. */
    if (D_0023BEA0->step >= 2 && D_0023BEA0->step < 7) {
        D_0023BE9C++;
        if (D_0023BE9C >= 0xE10) {
            D_0048C029[0] = -2;
        }
    }
    /* A session error, or the time ran out: end the session and the scenario. */
    if (D_0048C029[0] < 0) {
        D_0048C029[0] = -2;
        D_0023C290 = 1;
        route_session_op_810AC0_or_812B80();
        GamePhase_Enter(GAME_PHASE_SCENARIO_END);
    }
}

/* Phase 6: waits, once a frame, for the "our character has gone" mark (D_0048BF89, which room script command 0x60
   sets when the scenario sends our character away); then sets the mark D_0048BF8B (not known yet), ends the session
   and goes to phase 12 (the scenario's end). GameTask_RunPhase runs it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GamePhase_WaitForExitRequest(void) {
    if ((s8)D_0048BF89[0] != 0) {
        D_0048BF8B[0] = 1;
        route_session_op_810AC0_or_812B80();
        GamePhase_Enter(GAME_PHASE_SCENARIO_END);
    }
}

void LoadingText_Show(u8 room, u8 b, s32 c, s32 d);

#ifdef VERSION_F2
/* File 2 has its own fade check and its own versions of the two sound helpers this phase calls. */
s32 func_1BB080(void);
void RoomSounds_EndAndClearF2(void);
void request_bank0_event_sound(s32 on);
#define LevelFade_IsDone func_1BB080
#define RoomSounds_EndAndClear RoomSounds_EndAndClearF2
#define play_health_state_sound request_bank0_event_sound
#endif

/* Phase 3, going through a door to the next room: the screen fades to black and the sound stops, the next room
   loads, then the screen fades back in and play goes on (phase 2). Runs once a frame from GameTask_RunPhase.
   Step map (the step lives in gGame.step):
   0 clear the message queue, start the fade to black and turn the music down;
   1 wait for the fade; set the loading flag;
   2 stop every sound, clear the old room and take the next scenario and room;
   3 load the next room's resources;
   4 finish loading it and set the camera; clear the loading flag;
   5-6 two empty steps (5 runs on into 6);
   7 fade in from black and go back to phase 2 (play).
   Name: worked out from what it does.
   How the games differ: File 2 has its own fade check and sound helpers (the defines above), and turns channel 0
   down twice where File 1 also does channel 1.
   Games: Both games.
   Versions: Japanese. */
void GamePhase_ChangeRoom(void) {
    GameState *game = &gGame;

    switch (gGame.step) {
    case 0:
        clear_message_queue();
        zero_scene_auxiliary_sixteen_record_pool();
        LevelFade_ToColour(0x20, 0xFF000000);
        game->step++;
        configure_stream_channel_level_ramp(0, 0, 10);
        /* File 2 ramps channel 0 a second time where File 1 ramps channel 1. */
        configure_stream_channel_level_ramp(VER(1, 0), 0, 10);
    case 1:
        switch (LevelFade_IsDone()) {
        case 0:
            break;
        default:
            set_background_colour(0);
            game->step++;
            gOptions.unk10[2] = 1;
        }
        break;
    case 2:
        pause_ADXT_channel(0);
        pause_ADXT_channel(VER(1, 0));
        flSndAllStop();
        RoomSounds_EndAndClear();
        play_health_state_sound(0);
        Room_ClearForLeaving();
        gOptions.scenario = gOptions.unk20;
        gOptions.room = gOptions.nextRoom;
        gOptions.roomVariant = gWorldState.roomVariant[gOptions.nextRoom];
        game->step++;
        break;
    case 3:
        LoadingText_Show(gOptions.room, 0, 0, 1);
        Room_ClearWork();
        Room_ReloadResources();
        game->step++;
        break;
    case 4:
        Room_FinishLoading();
        Camera_SetDefaults();
        flCompact();
        game->step++;
        gOptions.unk10[2] = 0;
        break;
    case 5:
        game->step++;
    case 6:
        game->step++;
        break;
    case 7:
        play_health_state_sound(1);
        LevelFade_FromColour(0x78, 0xFF000000);
        GamePhase_Enter(GAME_PHASE_PLAYING);
        gOptions.doorTaken = 0;
        Ingame_StartDrawing();
        clear_text_window();
        select_font6_reset_text_workspace();
        break;
    }
}

#ifdef VERSION_F2
#undef LevelFade_IsDone
#undef RoomSounds_EndAndClear
#undef play_health_state_sound
#endif
