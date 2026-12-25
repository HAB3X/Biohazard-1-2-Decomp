/* FILE 2 ONLY | game > game flow > room change > game_phases_f2.c */
/* File 2's game phase for leaving the game (15) and its scenario opening music.
   Games: File 2 only.
   Versions: Japanese. */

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

/* Loads the map file just after the speech data in memory, at the next place whose number divides by 64 (the loader
   needs that). func_1D6FE0 (not named yet) does the load; func_1D6FA0 gives the speech data's size.
   GamePhase_LeaveGame calls it before the network screens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Game_LoadMapAfterSpeech(void) {
    s32 at = (s32)gOptions.speech;

    func_1D6FE0((at + func_1D6FA0(at) + 0x3F) & ~0x3F);
}

/* Phase 15, leaving the game after a scenario: it stops the fades, clears the screen and the game's tasks; online it
   loads the map and goes to the network screens, offline it frees the front end's work and goes to the front end;
   then it clears the picture memory. GameTask_RunPhase runs it, and go_to_network_screens starts it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts the opening music of End of the Road, Wild Things, Underbelly, Desperate Times and Flashback, streamed from
   the disc on the first sound channel (channel 0), from a file named by the scenario's number; nothing for the others.
   File 2's scenario opening phase calls it (that phase is still kept as the original machine code); you hear the
   scenario's opening music.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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
        /* Any other scenario: no music. Code note: match: the jump to the end, not a return, as in the original. */
        goto end;
    }
    prepare_stream_channel_afs_start(0, 0, (s32)name, 0);
end:
    ;
}
