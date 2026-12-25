/* FILE 2 ONLY | game > game flow > room change > game_task_f2.c */
/* File 2's game task start-up (in File 1 it is game_task_f1.c) and its cleanup callback.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "talkcond.h"
#include "ver.h"
#include "actord.h"
#include "gamecond.h"
#include "job.h"
#include "sce.h"
#include "task.h"
#include "tim2.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "engine_starting_up_decls.h"
#include "game_game_flow_room_change_f2_decls.h"

/* Sets the game up on the game task's first frame (GameTask_Run step 0), as a scenario starts: resets everything for a
   new game (func_005BA2B0), clears the two records that hold the scene's state, marks the game as in play, clears the
   debug setting D_0023BB94, enters phase 0, makes room for 4800 (0x12C0) records of model parts (the pieces each model
   is drawn from), stops any fade and registers the cleanup function. Setting the byte D_00306659 to 1 tells the title
   screen to come back to its main menu after the game.
   Name: worked out from what it does.
   How the games differ: File 2 also clears the options record's byte unkB and calls func_1AC0D0 at the end (neither
   is known yet).
   Games: File 2 only.
   Versions: Japanese. */
void GameTask_Init(void) {
    func_005BA2B0();
    clear_two_scene_state_blocks();
    gOptions.inGame = 1;
    D_0023BB94 = 0;
    gOptions.unkB = 0;
    GamePhase_Enter(GAME_PHASE_START);
    initialize_model_part_record_arena(0x12C0);
    LevelFade_Stop();
    gOptions.unk10[2] = 0;
    route_session_op_8101D0_or_811BB0(0);
    set_callback_slot_cleanup(4, GameTask_Cleanup);
    D_00306659[0] = 1;
    func_1AC0D0();
}

/* The game task's cleanup function, run when the task ends; it does nothing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GameTask_Cleanup(void) {
}
