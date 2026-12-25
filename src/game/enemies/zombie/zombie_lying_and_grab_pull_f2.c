/* FILE 2 ONLY | game > enemies > zombie > zombie_lying_and_grab_pull_f2.c */
/* File 2's zombie: the lying steps after a grab and for a while, and the start of the grab's pull.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "enums/scenario.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "gamedecl.h"
#include "job.h"
#include "actor_f2.h"
#include "actorm.h"
#include "item.h"
#include "options.h"
#include "talkcond.h"
#include "motionm.h"
#include "ver.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "actord.h"
#include "ctrl.h"
#include "script.h"
#include "vu0.h"
#include "actor_motion_step.h"
#include "actor_step.h"
#include "crow.h"
#include "game_effects_pool_decls.h"
#include "caterpillar_init_f1.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "trigger_zones_decls.h"

extern void (*jtbl_249DA8[2])(Thing *t);
extern void (*jtbl_249DC0[2])(Thing *t);

/* Action 1, step 28 (lying after a grab): runs the function of its current piece.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_LieAfterGrab(Thing *t) {
    jtbl_249DA8[t->act[2]](t);
}

/* Action 1, step 36 (lying for a while): runs the function of its current piece.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_LieForAWhile(Thing *t) {
    jtbl_249DC0[t->act[2]](t);
}

/* Starts the zombie's grab: goes to the next piece and sets a one-second timer.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartGrabPull(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->timer2 = 60 / gFrameStep;
    a->unkC9E = 1;
}
