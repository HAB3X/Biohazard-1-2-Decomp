/* FILE 1 ONLY | game > other characters > scripted jobs > scripted_jobs_goal_checks_f1.c */
/* Two tests of a scripted job: is the character at its goal, or near its place.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "options.h"
#include "gamedecl.h"
#include "thing.h"
#include "actor_step.h"
#include "other_characters_scripted_jobs_decls.h"

f32 Char_GetDistance(u8 *o, f32 *pos);



/* Answers 1 when the character is within 20 game units of its script goal. Npc_StepScriptedJob (scripted_jobs.c)
   calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_IsAtScriptGoal(u8 *o) {
    return Char_GetDistance(o, (f32 *)(o + CHR(0x1124))) < 20.0f;
}

/* Answers 1 when test_near_script_position passes or event flag 0x11 is set (bit 0x20000 of the first word of the event
   flags: the "Flag20000" of the name), else 0. Phase 4 of Npc_StepScriptedJob (scripted_jobs.c) waits on it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_AtGoalOrFlag20000(void *o) {
    if (test_near_script_position(o)) {
        return 1;
    }
    return (gWorldState.flagBanks[6][0] & 0x20000) != 0;
}
