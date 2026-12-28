// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > play_phase_f2.c */
/* File 2's phase 2, play: the frame that runs while you play. File 1's copy is room_change/game_phase_playing_f1.c. */

#include "common.h"
#include "options.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "play_phase_f2.h"

/* Phase 2, play: runs once a frame while you play (GameTask_RunPhase). It runs one frame of the game world and
   counts the play time, or, while the map is open, only the map. It leaves for a message (cutscene), for the next room
   when a door was taken, or for the end of the scenario.
   Online, going through a door also adds 150 frames to the time played when the files come from the hard disk, else
   360. Offline, the map stops play only on frames where it was already open: the frame that opens it returns at once.
   How the games differ: File 1 also has a debug button that ends the scenario, and leaves the game from the map.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GamePhase_Playing(void) {
    s32 i;
    DrawObjFull *p;

    gGame.unk2A = 0;
    D_491371[0] = gGame.mapOpen;
    if (gGame.ownCharOut == 1 && gGame.scenarioEnding == 1) {
        set_background_colour(0);
        gGame.unk2A = 1;
        /* match: mapOpen by its own address, so it is read again; as gGame.mapOpen the first read is used twice and one
           instruction goes. */
    } else if (D_0048C024[0] != 0) {
        for (p = gPlayers, i = 0; i < 8; i++, p++) {
            copy_mapped_input_to_actor(p);
        }
        Menu_Open(4, gGame.playerNo);
        gameplay_ui_update_dispatch();
        if (get_session_mode_byte() != 1 && D_0024ADA8 == 0 && D_491371[0] != gGame.mapOpen) {
            return;
        }
        /* match: one map step, shared with the branch below. The call written out twice is two instructions longer, and
           a label at the function's end puts it in another place. */
        goto map;
    } else {
        Game_UpdateFrame();
        if (Msg_IsUp() == 0) {
            if (Game_IsScenarioEnding() == 0) {
                PlayTime_Count();
                gGame.playFrames++;
                gGame.unkC8++;
                if (gOptions.doorTaken != 0) {
                    close_status_menu();
                    hide_virus_meter();
                    gGame.charactersSetUp = 1;
                    GamePhase_Enter(GAME_PHASE_CHANGE_ROOM);
                    if (get_session_mode_byte() == 1) {
                        if (gFilesFromHddOption[0] != 0) {
                            gGame.playFrames += 150;
                            gGame.unkC8 += 150;
                        } else {
                            gGame.playFrames += 360;
                            gGame.unkC8 += 360;
                        }
                    }
                }
                if (gGame.endScenario == 0) {
                map:
                    Map_UpdateOpenClose();
                    return;
                }
                set_background_colour(0);
                gGame.charactersSetUp = 1;
                gGame.scenarioEnding = 1;
                GamePhase_LeavePlay();
                stop_three_stream_channels();
                flSndAllStop();
                clear_frame_callbacks();
                GamePhase_Enter(GAME_PHASE_SCENARIO_END);
                return;
            }
        } else {
            set_background_colour(0);
            invalidate_local_registry_ownership();
            GamePhase_LeavePlay();
            GamePhase_Enter(GAME_PHASE_PLAY_MESSAGE);
            return;
        }
    }
    set_background_colour(0);
    GamePhase_LeavePlay();
    stop_three_stream_channels();
    flSndAllStop();
    clear_frame_callbacks();
    GamePhase_Enter(GAME_PHASE_SCENARIO_END);
}
