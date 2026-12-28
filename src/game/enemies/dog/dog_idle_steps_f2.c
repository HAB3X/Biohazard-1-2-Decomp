// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_idle_steps_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: two calm steps (watching the target, and idling while looking for
   one).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "dog.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_dog_decls.h"
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);

/* Action 1, step 6: the dog stands and watches its target, its head turned to it, in one of two animations (2 or 3, by
   the variant, the version of the step picked when it starts; always 2 for enemy type 65, which shares the dog's
   code). Each time the animation comes round it counts down its timer; when the count runs out, or the target is more
   than a quarter turn to the side, it chooses what to do next.
   Runs every frame of the step; you see the dog stand and stare at you.
   Name: worked out from what it does.

   How the games differ: File 1 has two steps for this (10 and 11).

   Games: File 2 only.
   Versions: Japanese. */
void Dog_IdleWaitStepF2(Thing *t) {
    s16 facing;
    s32 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->kind == 0x41) {
            Dog_ChangeMotion(t, 2, 0.0f);
        } else {
            Dog_ChangeMotion(t, (t->act[3] & 1) + 2, 0.0f);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            left = t->timer1 - 1;
            t->timer1 = left;
            if ((s16)left <= 0) {
                Dog_ChooseNextAction(t);
            } else {
                facing = t->targetAngle;
                if (facing >= 0x4001 || facing < -0x4000) {
                    Dog_ChooseNextAction(t);
                }
            }
        }
        break;
    }
    Dog_UpdateHeadTrack(t, 1);
}

/* Action 1, step 0: the dog idles while looking for a target.

   Pieces:
     0  start the idle animation: animation 0 or 1, as the variant (the version of the step picked at random) says
     1  each time it comes round, count its timer down; at 0 pick a calm step again (Dog_PickIdleStepF2). Meanwhile,
        once its interest in someone reaches 250 (of 8191; Enemy_PickTarget's interest limit, not a distance), it
        chooses by distance (Dog_ChooseByDistance)
     10 (a dog that was roaming) play animation 0xE first
     11 when that ends, back to piece 0
   Each frame its head looks straight ahead.
   Runs every frame of the step; you see the dog stand about.
   Name: worked out from what it does.

   How the games differ: File 1's Dog_IdleStep reacts to the target directly and plays animation 0x10 first.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_SearchIdleStepF2(Thing *t) {
    s32 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, t->act[3], 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            left = t->timer1 - 1;
            t->timer1 = left;
            if ((s16)left <= 0) {
                Dog_PickIdleStepF2(t);
            }
        } else if (Enemy_PickTarget(t, 250) != 0) {
            Dog_ChooseByDistance(t);
        }
        break;
    case 10:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0xE, 0.0f);
        break;
    case 11:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
    Dog_UpdateHeadTrack(t, 0);
}
