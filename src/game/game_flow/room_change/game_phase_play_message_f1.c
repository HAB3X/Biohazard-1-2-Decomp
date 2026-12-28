// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > game flow > room change > game_phase_play_message_f1.c */
/* File 1's phase 4: a message (cutscene) plays, then the room loads again.
   Games: File 1 only.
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
#include "engine_movies_decls.h"

#ifdef VERSION_F1_PAL
s32 Session_GetModeByJump(void);    /* SLES_515.89's main program, 0x1A8600: a jump to get_session_mode_byte */
#endif





/* Phase 4, a message (cutscene) plays in File 1: the screen fades to black, the message plays to its end, then the
   room loads again and play goes on (phase 2), or the scenario ends (phase 12) when it was the last scene or our
   character is out. Runs once a frame from GameTask_RunPhase.
   Step map (the step lives in gGame.step):
   0 tell the others we left the room, turn the music down and start the fade to black, 16 frames (about half a
     second); straight to 2 when the game record's mark unk65 is set (not known yet; Room_ClearForLeaving then frees
     the room's own models too);
   1 keep the world running until the fade is done, then stop every sound;
   2 stop the sounds, free the textures and start the message; when D_0048BF88[0] is 0 (not known yet; the scene's
     end and the results text clear it) it fades and goes to 4 instead;
   3 play the message until it ends, running its characters, enemies, faces, doors and effects each frame;
   4 the scenario ends here when the "end the scenario" request (gGame.endScenario) or ownCharOut (our character is out)
     is set, else open the message screen;
   5 free the scene's models, load the room again, fade in and go back to phase 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GamePhase_PlayMessage(void) {
    GameState *g = &gGame;
    DrawObjFull *p;
    s32 i;

    switch (gGame.step) {
    case 0:
        g->timer = 0;
        announce_own_player_left_room(gGame.playerNo); /* tell the other players' machines it has left its room */
        close_sound_bank_loader();
        if ((s8)g->unk65 != 0) {
            g->step = 2;
            break;
        }
        RoomSounds_EndAndClear();
        configure_stream_channel_level_ramp(0, 0, 10);
        configure_stream_channel_level_ramp(1, 0, 10);
        LevelFade_ToColour(0x10, 0xFF000000);
        run_pending_player_resets();
        g->step++;
        break;
    case 1:
        if (LevelFade_IsDone() != 0) {
            set_background_colour(0);
            MessageScreen_Start();
            pause_ADXT_channel(0);
            stop_stream_channel(1);
            stop_stream_channel(2);
            flSndAllStop();
            g->step++;
            break;
        }
        Game_UpdateFrame();
        break;
    case 2:
        pause_ADXT_channel(0);
        stop_stream_channel(1);
        stop_stream_channel(2);
        flSndAllStop();
        RoomSounds_EndAndClear();
        Vram_DeleteAllTextures();
        Msg_BeginNext();
        if (D_0048BF88[0] == 0) {
            LevelFade_ToColour(0x10, 0xFF000000);
            g->step = 4;
            break;
        }
        select_font6_reset_text_workspace();
        g->step++;
        break;
    /* Play the message; at its end start a one-frame fade to black. */
    case 3:
        if (Msg_PlayQueued() != 0) {
            LevelFade_ToColour(1, 0xFF000000);
            g->step++;
        }
        if (D_0035FFFF[0] != 1) {
            MsgPlay_UpdateActors(D_0035FFFF[0]);
            Enemy_UpdateAll();
            Face_UpdateMotion();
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
    /* The scene ended the scenario (unk29), or our character is out: go to the scenario's end. */
    case 4:
        if (g->endScenario != 0) {
            MsgPlay_End();
            g->unkA6 = 1;
            g->ownCharOut = 0;
            gOptions.scenario = D_0035FFFB[0];
            route_session_op_810AC0_or_812B80();
            GamePhase_Enter(GAME_PHASE_SCENARIO_END);
            stop_pad0_vibration();
            break;
        }
        if (g->ownCharOut != 0) {
            MsgPlay_End();
            g->unkA6 = 1;
            g->endScenario = 1;
            gOptions.scenario = D_0035FFFB[0];
            route_session_op_810AC0_or_812B80();
            GamePhase_Enter(GAME_PHASE_SCENARIO_END);
            stop_pad0_vibration();
            break;
        }
        MessageScreen_Start();
        set_background_colour(0);
        g->step++;
        break;
    /* Back to the room: free the scene's models, reload the room and its characters, fade in. */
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
            load_actor_weapon_sound_bank_sync(p);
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
        Mark_SendChanges();
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
        /* SLES_515.89 and the US discs then ask for the session mode and drop the answer. The call goes to a jump
           in the main program (0x1A8600 on PAL, 0x1AFFF0 on US v1.01) that leads to get_session_mode_byte. */
        Session_GetModeByJump();
#endif
        break;
    }
}
