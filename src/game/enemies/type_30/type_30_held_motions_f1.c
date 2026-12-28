/* FILE 1 ONLY | game > enemies > type 30 > type_30_held_motions_f1.c */
/* Enemy type 30, File 1: two of its dying steps. File 2 has the same code in type_30_falls_f2.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "actor_steps_f2.h"
void set_action_and_step_keeping_previous(Thing *t, s32 act, s32 step);
void spawn_linked_effects_72_73_74(Thing *t);
void switch_motion_with_action_blend(Thing *t, s32 motion);

/* Action 4, step 2: the dead enemy falls one way (animation 0x10) with its death effects, then lies dead (step 3,
   Enemy30_ShrinkAway, which shrinks it down into the floor).
   Nothing can hit it, and the players' aim and partners skip it.

   When the game runs it: once a frame in that step. In: o, the enemy. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Enemy30_FallWithEffectsStep(Thing *o) {
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(o, 0x10);
        spawn_linked_effects_72_73_74(o);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) > 0) {
            set_action_and_step_keeping_previous(o, 4, 3);
        }
        break;
    }
}

/* Action 4, step 6: as Enemy30_FallWithEffectsStep, but it falls the other way (animation 0x13) and then
   shrinks down into the floor (step 7, Enemy30_ShrinkAwayKeepHealth).

   When the game runs it: once a frame in that step. In: o, the enemy. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Enemy30_FallOtherWayStep(Thing *o) {
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(o, 0x13);
        spawn_linked_effects_72_73_74(o);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) > 0) {
            set_action_and_step_keeping_previous(o, 4, 7);
        }
        break;
    }
}
