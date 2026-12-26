// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > room change > game_task.c */
/* The game's main task: GameTask_RunPhase runs the phase in gGame.state once a frame. Phase 0 (start) and phase 1
   (enter the room) are here; the other phases are in the files beside it. Phases: 0 start, 1 enter room, 2 play, 3
   door to the next room, 4 a message plays, 5 before the online wait, 6 wait for the exit request, 7 online wait for
   the players, 8 back in the room, 12 scenario end, 13 results, 14 scenario intro, 15 leave the game.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "game_setup.h"
#include "room_change_decls.h"
#include "game_game_flow_room_change_decls.h"
#include "world_state.h"


void GamePhase_Start(void);
void GamePhase_EnterRoom(void);

#ifdef VERSION_F2
s32 func_1AC0A0(void);
void func_1AC0F0(void);
void GamePhase_RunPlay(void);
void GamePhase_PlayMessage(void);
void GamePhase_ResumeSuspendedGame(void);
void GamePhase_RunEnding(void);
void GamePhase_ShowResults(void);
void GamePhase_ScenarioIntro(void);
#endif


/* Runs the current game phase (gGame.state) once a frame for as long as a game is on: the phase decides what the
   player sees (playing, a door, a message, results ...). Before and after it come the online session's start- and
   end-of-frame work; phase 15 (leaving the game) returns before the end-of-frame work. GameTask_Run calls it.
   Name: worked out from what it does.
   How the games differ: File 2 skips the phase on a frame where func_1AC0A0() is not 0, calls func_1AC0F0 after it,
   and several of its phases are still unnamed (GamePhase_RunPlay is play, GamePhase_ResumeSuspendedGame back in the
   room, GamePhase_RunEnding the scenario's end, GamePhase_ShowResults the results, GamePhase_ScenarioIntro the
   scenario's opening).
   Games: Both games.
   Versions: Japanese. */
void GameTask_RunPhase(void) {
    route_session_op_810200_or_811DE0();
#ifdef VERSION_F2
    if (func_1AC0A0() == 0) {
#endif
    advance_queued_text_lifetimes();
    switch (gGame.state) {
    case GAME_PHASE_START:
        GamePhase_Start();
        break;
    case GAME_PHASE_ENTER_ROOM:
        GamePhase_EnterRoom();
        break;
    case GAME_PHASE_PLAYING:
#ifdef VERSION_F2
            GamePhase_RunPlay();
#else
        GamePhase_Playing();
#endif
        break;
    case GAME_PHASE_CHANGE_ROOM:
#ifdef VERSION_F2
            GamePhase_ChangeRoom();
#else
        GamePhase_ChangeRoom();
#endif
        break;
    case GAME_PHASE_PLAY_MESSAGE:
#ifdef VERSION_F2
            GamePhase_PlayMessage();
#else
        GamePhase_PlayMessage();
#endif
        break;
    case GAME_PHASE_BEFORE_ONLINE_WAIT:
        GamePhase_BeforeOnlineWait();
        break;
    case GAME_PHASE_WAIT_FOR_EXIT_REQUEST:
        GamePhase_WaitForExitRequest();
        break;
    case GAME_PHASE_WAIT_FOR_ONLINE_PLAYERS:
        GamePhase_WaitForOnlinePlayers();
        break;
    case GAME_PHASE_RETURN_TO_ROOM:
#ifdef VERSION_F2
            GamePhase_ResumeSuspendedGame();
#else
        GamePhase_ReturnToRoom();
#endif
        break;
    case GAME_PHASE_SCENARIO_END:
#ifdef VERSION_F2
            GamePhase_RunEnding();
#else
        func_005CECA0();
#endif
        break;
    case GAME_PHASE_SHOW_RESULTS:
#ifdef VERSION_F2
        GamePhase_ShowResults();
#else
        GamePhase_ShowResults();
#endif
        break;
    case GAME_PHASE_SCENARIO_INTRO:
#ifdef VERSION_F2
            GamePhase_ScenarioIntro();
#else
        GamePhase_ScenarioIntro();
#endif
        break;
    case GAME_PHASE_LEAVE_GAME:
#ifdef VERSION_F2
            GamePhase_LeaveGame();
#else
        GamePhase_LeaveGame();
#endif
        return;
    }
#ifdef VERSION_F2
    }
    func_1AC0F0();
#endif
    route_session_op_810840_or_812920();
}

/* The game task, run once a frame from the start of a game to its end: on its first frame it sets the game up
   (GameTask_Init), then it runs the game phase every frame (GameTask_RunPhase). The game starts it as a task (a job
   the game runs every frame), handing over the function's place rather than calling it, so no C code names it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GameTask_Run(Task *t) {
    switch (t->step) {
    case 0:
        GameTask_Init();
        t->step++;
        break;
    case 1:
        GameTask_RunPhase();
        break;
    }
}

/* Switches the game to phase state (see the list at the top of game_task.c) and starts it from step 0 with its
   counters and timer cleared. Every phase calls it to go on to the next.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GamePhase_Enter(s8 state) {
    gGame.state = state;
    gGame.step3 = 0;
    gGame.step2 = 0;
    gGame.step = 0;
    gGame.timer = 0;
}

/* Phase 0, the first frame of a game (GameTask_RunPhase). Offline, a suspended game the player chose to go on with
   (gBootInfo.resume) is loaded and goes to phase 8 (back into the saved room); a new game goes to phase 14 (the
   scenario's opening). Online it waits two frames, marks the session and goes to phase 5 (before the online wait).
   First it clears the options record's mark unk19 and runs func_001B69A0 (not named yet). When that sets unk19 again,
   a resumed game clears the "end the scenario" request (gGame.unk29) and a new or online game sets it, so that game
   ends at once.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GamePhase_Start(void) {
    switch (gGame.step) {
    case 0:
        gOptions.unk19 = 0;
        D_0023BE98 = 0;
        /* Online games take steps 1 and 2. */
        if (gOptions.online == 1) {
            gGame.step++;
            break;
        }
        func_001B69A0(1);
        /* Going on with a suspended game: load it and return to its room. */
        if (gBootInfo.resume != 0) {
            if (gOptions.unk19 != 0) {
                gGame.unk29 = 0;
                gOptions.unk19 = 0;
            }
            Game_InitSession();
            restore_saved_players();
            Scenario_LoadData();
            Scenario_LoadAllResources();
            GamePhase_Enter(GAME_PHASE_RETURN_TO_ROOM);
        /* A new game: the scenario's opening. */
        } else {
            if (gOptions.unk19 != 0) {
                gOptions.unk19 = 0;
                gGame.unk29 = 1;
            }
            GamePhase_Enter(GAME_PHASE_SCENARIO_INTRO);
        }
        Ingame_StartDrawing();
        break;
    case 1:
        gGame.step++;
        break;
    /* Online: mark the session and wait for the other players (phase 5). */
    case 2:
        set_session_byte_3243CD();
        func_001B69A0();
        if (gOptions.unk19 != 0) {
            gOptions.unk19 = 0;
            gGame.unk29 = 1;
        }
        GamePhase_Enter(GAME_PHASE_BEFORE_ONLINE_WAIT);
        break;
    }
}

/* Phase 1, in one frame: loads the current room with the loading flag set, sets the camera, fades in from black and
   goes on to phase 2 (play). GameTask_RunPhase runs it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GamePhase_EnterRoom(void) {
    gOptions.unk10[2] = 1;
    gGame.unk64 = 1;
    Room_ReloadResources();
    Room_FinishLoading();
    gGame.unk64 = 0;
    Camera_SetDefaults();
    LevelFade_FromColour(0x10, 0xFF000000);
    GamePhase_Enter(GAME_PHASE_PLAYING);
    Ingame_StartDrawing();
    select_font6_reset_text_workspace();
    gOptions.unk10[2] = 0;
}

/* Gets the rooms ready to go back into after a message or as a scenario opens (GamePhase_PlayMessage,
   GamePhase_ScenarioIntro): clears the room's working data and the effects, loads the scenario's resources and,
   unless the debug setting D_0023BB98 ("debug checks") is set, puts our player and the four player slots in the rooms
   saved for them (or all in the current room when ours has none saved).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Players_RestoreRooms(void) {
    s32 i;
    u8 id;

    Room_ClearWork();
    Effect_ResetPool();
    Scenario_LoadAllResources();
    /* Room 0 is "none saved". */
    if (D_0023BB98 == 0) {
        id = gWorldState.players[gGame.playerNo].room;
        if (id != 0) {
            gOptions.room = id;
            for (i = 3; i >= 0; i--) {
                gPlayers[i].room = gWorldState.players[i].room;
            }
        } else {
            for (i = 3; i >= 0; i--) {
                gPlayers[i].room = gOptions.room;
            }
        }
    }
    gOptions.roomVariant = gWorldState.roomVariant[gOptions.room];
}
