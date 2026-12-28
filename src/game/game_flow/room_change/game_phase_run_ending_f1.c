// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > game flow > room change > game_phase_run_ending_f1.c */
/* What File 1 does when a scenario ends: the film for being dead, for going on or for the ending, then the results.
   File 2's copies are game_phase_run_ending_f2.c and game_phase_run_ending_online_f2.c. */

#include "game_phase_run_ending_f1.h"
#include "enums/scenario.h"

/* Phase 12, how a scenario ends: online it hands over to GamePhase_RunEndingOnline; offline plays the game-over,
   continue or ending movies (skippable with a button press), stops sound and streams, and enters phase 13 (results).
   Games: File 1 only.
   Versions: Japanese. */
void GamePhase_RunEnding(void) {
    GameState *g;

#ifdef VERSION_F1_PAL
    /* SLES_515.89 has no online play, so no hand-over; it sets the background colour instead. */
    set_background_colour(0);
#else
    if (get_session_mode_byte() == 1) {
        GamePhase_RunEndingOnline();
        return;
    }
#endif
    g = &gGame;
    switch (gGame.step) {
    case 0:
#ifdef VERSION_F1_PAL
        /* SLES_515.89 notes the scenario and its file in the boot information, where the Japanese disc takes the
           scenario back from it. */
        gBootInfo.scenario = gOptions.scenario;
        gBootInfo.file = func_0034B080(gOptions.scenario);
#elif defined(VERSION_F1_US)
        /* The US discs make the session call here, and not where this phase is entered. */
        route_session_op_810AC0_or_812B80();
#else
        gOptions.scenario = gBootInfo.scenario;
#endif
        if (g->unkA6 != 0 && g->ownCharOut != 0) {
            clear_frame_callbacks();
            g->step = 3;
            break;
        }
        if (gBootInfo.titleCursor == 0) {
            D_00306659[0] = 3;
        }
        clear_frame_callbacks();
        switch (gOptions.scenario) {
        case SCENARIO_DECISIONS_DECISIONS:
            g->step = 10;
            stop_three_stream_channels();
            break;
        case SCENARIO_BELOW_FREEZING_POINT:
            g->step = 6;
            stop_three_stream_channels();
            break;
        default:
            g->timer = 30;
            g->step = 9;
            break;
        }
        break;
    case 1:
        if (LevelFade_IsDone() != 0) {
            set_background_colour(0);
            g->step++;
        }
        break;
    case 2:
        flSndAllStop();
        stop_three_stream_channels();
        Effect_ReleaseMovie();
        GamePhase_Enter(13);
        break;
    case 3:
        gGame.msgCount = 1;
        func_0034A600();
        g->timer = 150;
        g->step++;
        break;
    case 4:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer <= 0) {
            restore_channel_level_and_unpause(1);
            Fade_ResetAll();
            g->timer = 0;
            g->step++;
        }
        break;
    case 5:
        if (Movie_IsRunning() == 0) {
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
        }
        break;
    case 6:
        func_0034A6F0();
        g->timer = 150;
        Fade_ResetAll();
        g->step++;
        break;
    case 7:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer <= 0) {
            restore_channel_level_and_unpause(1);
            g->timer = 0;
            g->step++;
        }
        break;
    case 8:
        if (Movie_IsRunning() == 0) {
            Movie_Destroy();
            g->timer = 30;
            g->step++;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step++;
        }
        break;
    case 9:
        if (--g->timer <= 0) {
            flSndAllStop();
            stop_three_stream_channels();
            Effect_ReleaseMovie();
            route_session_op_810AC0_or_812B80();
            GamePhase_Enter(13);
        }
        break;
    case 10:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070A7D0, 0);
        g->timer = 150;
        g->step++;
        /* fallthrough */
    case 11:
        g->timer--;
        if (query_stream_channel_start_ready(1) != 0 || g->timer == 0) {
            func_0034A480(0);
            g->timer = 150;
            g->step++;
        }
        break;
    case 12:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer == 0) {
            conditionally_release_stream_start_wait(1);
            g->step++;
        }
        break;
    case 13:
        if (Movie_IsRunning() == 0) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 10;
            g->step++;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 10;
            g->step++;
        }
        break;
    case 14:
        if (--g->timer == 0) {
#ifdef VERSION_F1_PAL
            /* SLES_515.89 shows the second ending movie with subtitles in the chosen language. */
            prepare_captions();
            register_unique_render_callback_up(draw_queued_messages);
#endif
            prepare_stream_channel_afs_start(1, 0, (s32)D_0070A7F0, 0);
            g->timer = 150;
            g->step++;
        }
        break;
    case 15:
        g->timer--;
        if (query_stream_channel_start_ready(1) == 1 || g->timer == 0) {
            func_0034A480(1);
            g->timer = 150;
            g->step++;
        }
        break;
    case 16:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer == 0) {
#ifdef VERSION_F1_PAL
            start_captions();
#endif
            conditionally_release_stream_start_wait(1);
            g->step++;
        }
        break;
    case 17:
#ifdef VERSION_F1_PAL
        if (Movie_IsRunning() == 0) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
        } else {
            run_captions();
            if (gCtrl[0] & 0x8000) {
                unregister_render_callback(draw_queued_messages);
                clear_message_queue();
                gOptions.unk3C = 0;
                Movie_Destroy();
                g->timer = 30;
                g->step = 9;
            }
        }
#else
        if (Movie_IsRunning() == 0) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
        } else if (gCtrl[0] & 0x8000) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
        }
#endif
        break;
    }
}


/* Online scenario-end phase: handles disconnection error screens (Error.tm2) as well as the game-over, continue and
   ending movies before advancing to results (phase 13) or leaving the game (phase 15).
   Games: File 1 only.
   Versions: Japanese. */
void GamePhase_RunEndingOnline(void) {
    GameState *g = &gGame;

    switch (gGame.step) {
    case 0:
#ifdef VERSION_F1_US
        /* The US discs wait here until what is still to be sent has gone, unless the line is down, and then make
           the session call that the Japanese disc makes where this phase is entered. */
        if (D_0048C029[0] >= 0 && count_pending_send_bytes() != 0) {
            break;
        }
        route_session_op_810AC0_or_812B80();
#endif
        gOptions.scenario = gBootInfo.scenario;
        if (D_0048C029[0] < 0) {
            if ((s8)g->unk_C8[1] == -2) {
                clear_frame_callbacks();
                g->step = 3;
                break;
            }
        } else {
            func_008244F0(2);
        }
        if (g->unkA6 != 0 && g->ownCharOut != 0) {
            clear_frame_callbacks();
            g->step = 3;
            break;
        }
        clear_frame_callbacks();
        switch (gOptions.scenario) {
        case SCENARIO_DECISIONS_DECISIONS:
            g->step = 13;
            stop_three_stream_channels();
            return;
        case SCENARIO_BELOW_FREEZING_POINT:
            g->step = 6;
            stop_three_stream_channels();
            break;
        default:
            g->timer = 30;
            g->step = 11;
            break;
        }
        break;
    case 1:
        if (LevelFade_IsDone() != 0) {
            set_background_colour(0);
            g->step++;
        }
        break;
    case 2:
        flSndAllStop();
        stop_three_stream_channels();
        Effect_ReleaseMovie();
        GamePhase_Enter(13);
        break;
    case 3:
        if (D_0048C029[0] < 0) {
            ErrorPicture_Load();
            g->timer = 150;
            g->step = 9;
            AreaFade_Start(10);
        } else {
            gGame.msgCount = 1;
            func_0034A600();
            g->timer = 150;
            g->step++;
        }
        break;
    case 4:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer <= 0) {
            restore_channel_level_and_unpause(1);
            Fade_ResetAll();
            g->timer = 0;
            g->step++;
        }
        break;
    case 5:
        if (Movie_IsRunning() == 0) {
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        }
        break;
    case 6:
        func_0034A6F0();
        g->timer = 150;
        Fade_ResetAll();
        g->step++;
        break;
    case 7:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer <= 0) {
            restore_channel_level_and_unpause(1);
            g->timer = 0;
            g->step++;
        }
        break;
    case 8:
        if (Movie_IsRunning() == 0) {
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        }
        break;
    case 9:
        if (g->timer != 0) {
            g->timer--;
        }
        if (g->timer < 31 && ((gCtrl[0] & 0xFFF0) || g->timer == 0)) {
            g->step++;
            AreaFade_Start(9);
            g->timer = 10;
        }
        ErrorPicture_Draw();
        break;
    case 10:
        if (--g->timer == 0) {
            ErrorPicture_Release();
            g->step++;
        } else {
            ErrorPicture_Draw();
        }
        break;
    case 11:
        if (--g->timer <= 0) {
            flSndAllStop();
            stop_three_stream_channels();
            Effect_ReleaseMovie();
            g->timer = 0;
            g->step++;
        }
        break;
    case 12:
        if (D_0048C029[0] == -2) {
            LevelFade_Stop();
            Fade_ResetAll();
            Backdrop_Init(0);
            Letterbox_Start(1, 1);
            TexCache_FreeAll();
            GamePhase_Enter(15);
        } else {
            GamePhase_Enter(13);
        }
        break;
    case 13:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070A7D0, 0);
        g->timer = 150;
        g->step++;
        /* fallthrough */
    case 14:
        g->timer--;
        if (query_stream_channel_start_ready(1) != 0 || g->timer == 0) {
            func_0034A480(0);
            g->timer = 150;
            g->step++;
        }
        break;
    case 15:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer == 0) {
            conditionally_release_stream_start_wait(1);
            g->step++;
        }
        break;
    case 16:
        if (Movie_IsRunning() == 0) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 10;
            g->step++;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 10;
            g->step++;
        }
        break;
    case 17:
        if (--g->timer == 0) {
            prepare_stream_channel_afs_start(1, 0, (s32)D_0070A7F0, 0);
            g->timer = 150;
            g->step++;
        }
        break;
    case 18:
        if (--g->timer == 0) {
            func_0034A480(1);
            g->timer = 150;
            g->step++;
        }
        break;
    case 19:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer == 0) {
            conditionally_release_stream_start_wait(1);
            g->step++;
        }
        break;
    case 20:
        if (Movie_IsRunning() == 0) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        } else if (gCtrl[0] & 0x8000) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        }
        break;
    }
}

