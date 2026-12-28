// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > game flow > room change > game_phase_scenario_intro_f1.c */
/* File 1's phase 14: how a scenario begins, and its opening music.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "enums/character.h"
#include "enums/scenario.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "game_game_flow_game_setup_decls.h"
#include "game_scripts_decls.h"
#include "game_setup.h"
#include "game_game_flow_room_change_f1_decls.h"
#include "game_game_flow_messages_decls.h"

extern u32 gCtrl[];        /* buttons pressed this frame (unsized: not $gp-relative) */
extern char *D_006DA350[];      /* Outbreak's music by our character: without Mark */
extern char *D_006DA370[];      /* ... with Mark */
void start_owned_e3_mix_adx_on_channel_zero(s32 a);
void Movie_PlayOpening(void);
s32 Movie_GetState(void);
void ScenarioIntro_StartMusic(s16 a);
void Room_SendMemberNotice(s32 a);

/* Phase 14, how a scenario begins in File 1: the player sees Outbreak's opening movie (offline only; game bit 0x8000
   skips it, whichever button the button map gives it), then the scenario's opening scenes with their music, then the
   first room fades in (phase 1). Runs once a frame from GameTask_RunPhase.
   Step map (the step lives in gGame.step; times are frames at 30 a second):
   0 set the scenario up and load its data;
   1 online, or any scenario but Outbreak, skips to 6; else start the movie's sound;
   2-3 start the opening movie when the sound stream is ready;
   4 when it ends wait 40 frames (1.3 seconds), or 90 (3 seconds) after a skip;
   5 count that wait down;
   6 run the room's start script (the room's own little program that sets it up); play its queued opening scenes
     with music, streamed from the disc (7), or, with none queued, go to 9. A feature check (0x62) would show them
     all at once without music, but it is off in the released game (disabled_feature_query_zero always answers 0);
   7 start the first scene and its movies when the music stream is ready;
   8 play the scene until its movie ends or it is skipped (online: when every player has pressed skip);
   9 fade out for 5 or 10 frames, put the players in their rooms and go to phase 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GamePhase_ScenarioIntro(void) {
    GameState *g = &gGame;
    u32 i;
    s32 n;

    switch (g->step) {
    case 0:
        Scenario_SetFromBootInfo(g);
        gGame.endScenario = 0;
        Game_InitSession();
        Scenario_LoadData();
        g->unkA = 0;
        g->unkC = 0;
        g->step++;
        break;
    case 1:
        if (get_session_mode_byte() == 1) {
            g->step += 5;
            break;
        }
        if (gOptions.scenario != SCENARIO_OUTBREAK) {
            g->step += 5;
            break;
        }
        g->timer = 0;
        g->step++;
        start_owned_e3_mix_adx_on_channel_zero(1);
        break;
    case 2:
        if (query_stream_channel_start_ready(0) != 0) {
            gOptions.unk3C =1;
            Movie_PlayOpening();
            g->step++;
        }
        break;
    case 3:
        if (Movie_GetState() == 2) {
            conditionally_release_stream_start_wait(0);
            g->step++;
        }
        break;
    case 4:
        if (Movie_IsRunning() == 0) {
            gOptions.unk3C =0;
            Movie_Destroy();
            g->timer = 0x28;
            g->step++;
            break;
        }
        if (g->unkA == 1) {
            gOptions.unk3C =0;
            Movie_Destroy();
            stop_three_stream_channels();
            g->timer = 0x5A;
            g->step++;
        }
        switch (gCtrl[0] & 0x8000) {
        case 0:
            break;
        default:
            g->unkA = 1;
            break;
        }
        break;
    case 5:
        if (--g->timer == 0) {
            g->step++;
            stop_three_stream_channels();
        }
        break;
    case 6:
        Script_RunRoomStart();
        if (disabled_feature_query_zero(0x62) == 0 && gMsgQueueReadPos != gMsgQueueWritePos) {
            ScenarioIntro_StartMusic(gMsgQueueReadPos);
            g->step++;
            break;
        }
        for (;;) {
            if (gMsgQueueReadPos == gMsgQueueWritePos) {
                break;
            }
            Msg_ShowNext(gMsgQueueReadPos);
        }
        g->msgPlaying = 0;
        g->unkCA = 0;
        g->step += 3;
        g->unkC = 5;
        break;
    case 7:
        if (query_stream_channel_start_ready(1) != 0) {
            gOptions.unk3C =1;
            if (gMsgQueueReadPos != gMsgQueueWritePos) {
                Msg_ShowNext(gMsgQueueReadPos);
                Msg_StartCuePlayback();
                Movie_PlayMessageMovies();
            }
            g->step++;
        }
        break;
    /* Play the opening scene; skip button 0x8000 ends it (online it asks the others first). */
    case 8:
        if (Movie_IsRunning() == 0) {
            g->step++;
            g->unkC = 10;
            g->msgPlaying = 0;
            g->unkCA = 0;
            Movie_Destroy();
            stop_three_stream_channels();
            clear_message_queue();
            break;
        }
        if (g->step2 == 0 && Movie_GetState() == 2) {
            conditionally_release_stream_start_wait(1);
            g->step2 = 1;
        }
        Msg_RunFrame();
#ifdef VERSION_F1_PAL
        if (g->step2 == 0) {    /* SLES_515.89 waits here until the film has started */
            break;
        }
#endif
        if (get_session_mode_byte() == 1) {
            n = 0;
            for (i = 0; i < gCharacterCount; i++) {
                if (g->unkCB & (1 << i)) {
                    n++;
                }
            }
            if (n == gCharacterCount) {
                Movie_Destroy();
                stop_three_stream_channels();
                break;
            }
        } else if (g->unkC != 0) {
            Movie_Destroy();
            stop_three_stream_channels();
            break;
        }
        if (gCtrl[0] & 0x8000) {
            if (get_session_mode_byte() == 1) {
                Room_SendMemberNotice(2);
            } else {
                g->unkC = 5;
            }
        }
        break;
    case 9:
        AreaFade_Start(6);
        if (--g->unkC == 0) {
            Fade_ResetAll();
            Players_RestoreRooms();
            GamePhase_Enter(GAME_PHASE_ENTER_ROOM);
        }
        break;
    }
}


/* Says whether Mark is one of the characters in this game: 1 yes, 0 no (online it reads the four players' roster).
   ScenarioIntro_StartMusic uses it to pick Outbreak's opening tune.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 IsMarkInGame(void) {
    s32 i;

#ifndef VERSION_F1_PAL

    if (get_session_mode_byte() == 1) {
        for (i = 0; i < 4; i++) {
            if (gPeerCharacters[i][0] == CHARACTER_MARK) {
                return 1;
            }
        }
        return 0;
    }
#endif
    for (i = 0; i < gCharacterCount; i++) {
        if (gPlayers[i].character == CHARACTER_MARK) {
            return 1;
        }
    }
    return 0;
}

/* Starts the opening tune of the scenario's first scene on stream channel 1 (GamePhase_ScenarioIntro step 6):
   Outbreak picks by our character from one list when Mark is not in the game and another when he is; The Hive, Below
   Freezing Point and Decisions, Decisions have one tune each; Hellfire none. The argument is not read.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ScenarioIntro_StartMusic(s16 a) {
    switch (gOptions.scenario) {
    case SCENARIO_OUTBREAK:
        if (IsMarkInGame() == 0) {
            prepare_stream_channel_afs_start(1, 0, (s32)D_006DA350[gPlayers[gGame.playerNo].character], 0);
        } else {
            prepare_stream_channel_afs_start(1, 0, (s32)D_006DA370[gPlayers[gGame.playerNo].character], 0);
        }
        break;
    case SCENARIO_HELLFIRE:
        break;
    case SCENARIO_THE_HIVE:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070AEA0, 0);
        break;
    case SCENARIO_BELOW_FREEZING_POINT:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070AEC0, 0);
        break;
    case SCENARIO_DECISIONS_DECISIONS:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070AEE0, 0);
        break;
    }
}
