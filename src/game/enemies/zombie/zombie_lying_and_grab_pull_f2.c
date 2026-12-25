/* FILE 2 ONLY | game > enemies > zombie > zombie_lying_and_grab_pull_f2.c */
/* File 2's zombie: the lying steps after a grab and for a while, and the start of the grab's pull.

   When the game runs them: each runs every frame the zombie is in its step or piece.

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

/* Action 1, step 28 (on the floor after a grab, when the player broke free): runs its current piece (jtbl_249DA8,
   kept in zombie_step_pairs_f2.c as D_00249DA8): 0 func_006783F0 starts it, 1 Zombie_PauseTickEndAtZero waits, then
   it gets up. You see it lie where it fell, then rise.
   Runs every frame it is in action 1, step 28.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_LieAfterGrab(Thing *t) {
    jtbl_249DA8[t->act[2]](t);
}

/* Action 1, step 36 (lying still for a while, 2 seconds from Zombie_SetWait): runs its current piece (jtbl_249DC0,
   kept in zombie_step_pairs_f2.c as D_00249DC0): 0 func_00679180 starts it, 1 Zombie_LieForAWhileCountdown counts
   the wait down.
   Runs every frame it is in action 1, step 36.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_LieForAWhile(Thing *t) {
    jtbl_249DC0[t->act[2]](t);
}

/* Starts a File 2 zombie's first kind of grab: a one-second timer (timer2) for the reach, and its animation does not
   move it this frame (unkC9E); then the next piece (Zombie_FirstGrabConnect). You see it reach for you.
   Runs once, as piece 0 of action 2, step 0 (its first kind of hold; D_00726A60).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartGrabPull(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->timer2 = 60 / gFrameStep;
    a->unkC9E = 1;
}
