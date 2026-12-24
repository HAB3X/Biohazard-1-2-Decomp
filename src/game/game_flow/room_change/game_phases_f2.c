/* FILE 2 ONLY | game > game flow > room change > game_phases_f2.c */
/* File 2's phases for a door to the next room (3) and leaving the game (15), and its scenario opening music. */

#include "common.h"
#include "enums/scenario.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "talkcond.h"
#include "job.h"
#include "sce.h"
#include "task.h"
#include "tim2.h"
#include "itemm.h"
#include "gamem.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "engine_not_sorted_yet_decls.h"
#include "game_game_flow_room_change_f2_decls.h"

/* File 2 behaviour drafts: readable C that does what the original does but is not byte-identical. Build with
   -DNON_MATCHING to compile them; the matching build ignores them. */

/* Passes the next multiple of 64 bytes after the speech data's block to the map loader.
   File 2 only. */
void Game_LoadMapAfterSpeech(void) {
    s32 at = (s32)gOptions.speech;

    func_1D6FE0((at + func_1D6FA0(at) + 0x3F) & ~0x3F);
}

/* Phase 15: clears the screen after the scenario and goes to the network screens (online) or to the front end.
   File 2 only. */
void GamePhase_LeaveGame(void) {
    func_1AEDF0();
    LevelFade_Stop();
    Fade_ResetAll();
    Backdrop_Init(0);
    Letterbox_Start(1, 1);
    GameTask_Cleanup();
    gOptions.unkB = 0;
    if (gOptions.online == 1) {
        Game_LoadMapAfterSpeech();
        release_room_resources();
        func_1B7A10();
    } else {
        clr_shell_work();
        go_to_front_end();
    }
    flPS2VramFullClear();
}

/* Starts the opening music, on stream channel 0, of End of the Road, Wild Things, Underbelly, Desperate Times and
   Flashback, from a file named by the scenario number.
   File 2 only. */
void ScenarioIntro_StartMusic(void) {
    char name[256];
    u16 room = gOptions.scenario;

    switch (room) {
    case SCENARIO_END_OF_THE_ROAD:
    case SCENARIO_WILD_THINGS:
        sprintf(name, D_007526E0, room);
        break;
    case SCENARIO_UNDERBELLY:
    case SCENARIO_DESPERATE_TIMES:
    case SCENARIO_FLASHBACK:
        sprintf(name, D_00752700, room);
        break;
    default:
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: a plain return here
           adds a second branch after the last case. */
        goto end;
    }
    prepare_stream_channel_afs_start(0, 0, (s32)name, 0);
end:
    ;
}
