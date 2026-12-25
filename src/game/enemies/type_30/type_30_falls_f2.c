/* FILE 2 ONLY | game > enemies > type 30 > type_30_falls_f2.c */
/* Enemy type 30, File 2: two of its dying steps. File 1 has the same code in type_30_held_motions_f1.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "actor_steps_f2.h"
void switch_motion_with_action_blend(Thing *t, s32 motion);
void spawn_linked_effects_72_73_74(void *o);
void set_action_and_step_keeping_previous(Thing *t, s32 act, s32 step);

/* Action 4, step 2 (File 2): the dead enemy falls one way (animation 0x10) with its death effects, then lies dead (step
   3). Nothing can hit it, and partners ignore it.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Name: from a community label, not checked against the game.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_FallWithEffectsStep(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 0x10);
        spawn_linked_effects_72_73_74(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            set_action_and_step_keeping_previous(t, 4, 3);
        }
        break;
    }
}

/* Action 4, step 6 (File 2): as Enemy30_FallWithEffectsStep, but it falls the other way (animation 0x13) and then fades
   (step 7).

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Name: from a community label, not checked against the game.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_FallOtherWayStep(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 0x13);
        spawn_linked_effects_72_73_74(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            set_action_and_step_keeping_previous(t, 4, 7);
        }
        break;
    }
}
