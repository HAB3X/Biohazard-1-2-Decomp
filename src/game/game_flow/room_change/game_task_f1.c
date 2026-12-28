// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > game flow > room change > game_task_f1.c */
/* File 1's game task start-up and its cleanup callback.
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
#include "engine_starting_up_decls.h"


/* Sets the game up on the game task's first frame (GameTask_Run step 0), as a scenario starts: resets everything for a
   new game (func_005BA2B0), clears the two records that hold the scene's state, marks the game as in play, clears the
   debug setting D_0023BB94, enters phase 0, makes room for 4800 (0x12C0) records of model parts (the pieces each model
   is drawn from), stops any fade and registers the cleanup function. Setting the byte D_00306659 to 1 tells the title
   screen to come back to its main menu after the game.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GameTask_Init(void) {
    func_005BA2B0();
    clear_two_scene_state_blocks();
    gOptions.inGame = 1;
    D_0023BB94 = 0;
#ifdef VERSION_F1_PAL
    gOptions.unkB = 0;
#endif
    GamePhase_Enter(GAME_PHASE_START);
    initialize_model_part_record_arena(0x12C0);
    LevelFade_Stop();
    gOptions.unk10[2] = 0;
    route_session_op_8101D0_or_811BB0(0);
    set_callback_slot_cleanup(4, GameTask_Cleanup);
#ifdef VERSION_F1_PAL
    D_00306659[6] = 0;
#endif
    D_00306659[0] = 1;
}

/* The game task's cleanup function, run when the task ends; it does nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GameTask_Cleanup(void) {
}
