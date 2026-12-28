// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > game flow > room change > game_phase_play_message_f2.c */
/* File 2's phase 4: a message comes up and plays. */

#include "common.h"
#include "game_phase_play_message_f2.h"

/* Phase 4, a message that is played: fades out, collects the characters, runs the message until it ends, then reloads
   the room and goes back to phase 2 (or leaves for phase 12 when the scenario ends).
   Runs when GameTask_RunPhase calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GamePhase_PlayMessage(void) {
    GameState *g = &gGame;
    DrawObjFull *p;
    s32 i;

    switch (gGame.step) {
    case 0:
        g->timer = 0;
        announce_own_player_left_room(gGame.playerNo);
        close_sound_bank_loader();
        if ((s8)g->unk65 != 0) {
            g->step = 2;
            break;
        }
        RoomSounds_EndAndClearF2();
        configure_stream_channel_level_ramp(0, 0, 10);
        configure_stream_channel_level_ramp(0, 0, 10);
        LevelFade_ToColour(0x10, 0xFF000000);
        update_flagged_player_objects();
        g->step++;
        break;
    case 1:
        set_background_colour(0);
        if (func_1BB080() != 0) {
            set_background_colour(0);
            MessageScreen_Start();
            pause_ADXT_channel(0);
            stop_stream_channel(0);
            stop_stream_channel(1);
            flSndAllStop();
            g->step++;
            break;
        }
        Game_UpdateFrame();
        break;
    case 2:
        pause_ADXT_channel(0);
        stop_stream_channel(0);
        stop_stream_channel(1);
        flSndAllStop();
        RoomSounds_EndAndClearF2();
        func_34C200();
        Msg_BeginNext();
        if (D_0048BF88[0] == 0) {
            LevelFade_ToColour(0x10, 0xFF000000);
            g->step = 4;
            break;
        }
        select_font6_reset_text_workspace();
        g->step++;
        break;
    case 3:
        if (Msg_PlayQueued() != 0) {
            LevelFade_ToColour(1, 0xFF000000);
            g->step++;
        }
        if (D_0035FFFF[0] != 1) {
            MsgPlay_UpdateActors(D_0035FFFF[0]);
            Enemy_UpdateAll();
            func_00652D20();
            Players_RunTransition();
            Npcs_PoseSkeletons();
            Enemies_PoseSkeletons();
            Players_FinishFaces();
            Room_UpdateDoorsAndSwitches();
            Actor_UpdateActiveBank();
            func_005437C0();
            Effect_UpdateAll();
            run_four_active_large_callbacks();
        }
        break;
    case 4:
        if (g->endScenario != 0) {
            MsgPlay_End();
            g->unkA6 = 1;
            g->ownCharOut = 0;
            gOptions.scenario = D_0035FFFB[0];
            GamePhase_Enter(GAME_PHASE_SCENARIO_END);
            stop_pad0_vibration();
            break;
        }
        if (g->ownCharOut != 0) {
            MsgPlay_End();
            g->unkA6 = 1;
            g->endScenario = 1;
            gOptions.scenario = D_0035FFFB[0];
            GamePhase_Enter(GAME_PHASE_SCENARIO_END);
            stop_pad0_vibration();
            break;
        }
        MessageScreen_Start();
        set_background_colour(0);
        g->step++;
        break;
    case 5:
        clear_room_queue_counts();
        for (p = gPlayers, i = 0; i < 8; p++, i++) {
            CharModel_ClearSlot(i, p);
        }
        release_motion_family0();
        Room_ClearForLeaving();
        MsgPlay_End();
        D_0048BF50[0] = 0;
        if ((s8)g->unk65 != 0) {
            g->unk65 = 0;
            Players_RestoreRooms();
        } else {
            g->charactersSetUp = 1;
        }
        if (gGame.unk37 == 0) {
            g->unk37 = 3;
        }
        Room_Reload();
        gOptions.doorTaken = 0;
        for (p = gPlayers, i = 0; i < 8; p++, i++) {
            WeaponSound_LoadBank(p);
        }
        Players_Update();
        Enemy_UpdateAll();
        Npcs_PoseSkeletons();
        Enemies_PoseSkeletons();
        LevelFade_FromColour(0x10, 0xFF000000);
        GamePhase_Enter(GAME_PHASE_PLAYING);
        Ingame_StartDrawing();
        select_font6_reset_text_workspace();
        ItemSlot_ClearAllReservations();
        Grid_ClearPushes();
        Mark_SendChanges();
        break;
    }
}
