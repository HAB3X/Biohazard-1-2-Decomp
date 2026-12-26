/* FILE 2 ONLY | game > enemies > crow > crow_move_steps_f2.c */
/* File 2's crow: two of the steps of its "moving about" action (action 1). In both, the crow plays one animation on the
   spot and keeps an eye out for someone to attack.

   How to read it: act[0] is the enemy's action, act[1] the step of that action, and act[2] how far through the step it
   is. The game calls the step's function once a frame.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers: play runs at 30 frames a second. A count written N / gFrameStep (the frame step, 2 in play) lasts N 60ths
   of a second, so 60 / gFrameStep is one second. Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_type30.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "hurt_terminal_step.h"
#include "vu0.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "tentacle_tip.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "collapse_and_room_sound_steps_f2_decls.h"

/* Which row of the table of random waits this crow uses. The crow is handled here through the "character" type, which
   has no name for this field, so it is read by its place (0xCA2 bytes in). */
#define CROW_WAIT_ROW(o) FIELD(o, u8, 0xCA2)

/* Step 3 of the crow's moving action: it plays animation 3 once and looks for someone to attack.

   What the player sees: a crow stays where it is, moving on the spot. If someone comes near it waits a moment, and if
   they are still near, it takes off after them. If nobody comes, it goes on to another move.
   When the game runs it: once a frame while the crow is in action 1, step 3.
   In: o, the crow.
   Out: nothing; the crow itself is changed.

   The pieces, by the number in o->act[2]:
        0  start the animation
        1  play it and watch for a target
        2  a target was seen: wait a random time, then look again
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Crow_MoveStep3F2(DrawObjFull *o) {
    s16 t; /* the wait counter, one less */

    switch (o->act[2]) {
    case 0:
        /* Piece 0: start animation 3 from its first frame (nothing changes if it is already playing). */
        o->act[2]++;
        Crow_SetMotion((Thing *)o, 3, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        /* Piece 1. timer3 is not zero when something has stirred the crow (what sets it is not known yet): it takes
           off, or picks its next move, at once. */
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        /* The animation is moved on by one frame. The answer 2 says it has reached its end: pick the next move. */
        } else if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(o);
        /* Otherwise look for a target. 250 is how interested the crow must be in someone to pick them (its interest
           grows as they stay near or in view). With one picked, wait a random number of frames in piece 2. */
        } else if (Enemy_PickTarget(o, 250)) {
            o->act[2]++;
            o->timer0 = Enemy_RollWaitFrames(CROW_WAIT_ROW(o));
        }
        break;
    case 2:
        /* Piece 2: again, a stirred crow acts at once. */
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        } else {
            /* Count the wait down. When it is over, look again: with a target still there, take off; if not, back to
               piece 1. */
            t = o->timer0 - 1;
            o->timer0 = t;
            if (t < 0) {
                if (Enemy_PickTarget(o, 250)) {
                    Crow_TakeOffOrChooseNextStepF2(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* keep the animation going */
        break;
    }
}

/* Step 4 of the crow's moving action: the same as step 3 (Crow_MoveStep3F2 above), with animation 4.

   What the player sees: a crow moves on the spot; if someone stays near, it takes off after them.
   When the game runs it: once a frame while the crow is in action 1, step 4.
   In: o, the crow.
   Out: nothing; the crow itself is changed.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Crow_MoveStep4F2(DrawObjFull *o) {
    s16 t; /* the wait counter, one less */

    switch (o->act[2]) {
    case 0:
        /* Piece 0: start animation 4. */
        o->act[2]++;
        Crow_SetMotion((Thing *)o, 4, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        /* Piece 1: a stirred crow (timer3) acts at once; at the animation's end (the answer 2: the animation has
           looped) pick the next move; otherwise look for a target (interest of 250 or more) and, with one, wait a
           random time in piece 2. */
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        } else if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(o);
        } else if (Enemy_PickTarget(o, 250)) {
            o->act[2]++;
            o->timer0 = Enemy_RollWaitFrames(CROW_WAIT_ROW(o));
        }
        break;
    case 2:
        /* Piece 2: count the wait down; then take off if the target is still there, or go back to piece 1. */
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        } else {
            t = o->timer0 - 1;
            o->timer0 = t;
            if (t < 0) {
                if (Enemy_PickTarget(o, 250)) {
                    Crow_TakeOffOrChooseNextStepF2(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* keep the animation going */
        break;
    }
}
