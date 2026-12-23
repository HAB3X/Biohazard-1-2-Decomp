/* FILE 1 ONLY | game > other characters > scripted jobs > scripted_jobs_goal_checks_f1.c */
/* GAME.BIN (File 1 only): small functions of the actors, rooms and scripts. */

#include "common.h"
#include "world_state.h"
#include "options.h"
#include "gamedecl.h"
#include "thing.h"
#include "actor_step.h"
#include "other_characters_scripted_jobs_decls.h"

f32 Char_GetDistance(u8 *o, f32 *pos);



/* Tells whether the actor is within 20 units of its script goal (0x1124).
   File 1 only. */
s32 Npc_IsAtScriptGoal(u8 *o) {
    return Char_GetDistance(o, (f32 *)(o + 0x1124)) < 20.0f;
}

/* Tells whether the actor has reached its script position or global flag 0x20000 is set.
   File 1 only. */
s32 Npc_AtGoalOrFlag20000(void *o) {
    if (test_near_script_position(o)) {
        return 1;
    }
    return (gWorldState.flagBanks[6][0] & 0x20000) != 0;
}
