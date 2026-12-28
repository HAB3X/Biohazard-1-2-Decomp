/* FILE 2 ONLY | game > enemies > dog > dog_hurt_steps_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: going down (Dog_LieDownStepF2) and choosing what follows a hit
   (Dog_ChooseAfterHitF2).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"
#include "giant_spider_decls.h"

void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Dog_StartDown(Thing *t);

void Dog_StartAction(Thing *t, s32 a, s32 b);

/* Action 4, step 4: the dog goes down (animation 0x23, dropping to the ground, always from its start), then lies there
   or, dead, fades away (Dog_StartDown). Nothing can hit it or aim at it meanwhile.
   Runs every frame of the step (from File 2's table of down steps); you see the dog drop to the ground.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_LieDownStepF2(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->motion = -1;
        Dog_ChangeMotion(t, 0x23, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* Decides what follows a hit. With no health left, or its knock-down count at 1000 or more, the dog goes down: after a
   recoil (step 2) it falls (action 3, step 3), else it goes down (action 4, step 3). Otherwise it goes after its
   target: action 1, step 4 when the target is more than 300 game units away, else the usual choice
   (Dog_ChooseNextAction).
   Called when a hurt animation ends. Distances are game units.
   Name: worked out from what it does.

   How the games differ: File 1's Dog_ChooseAfterHit always rushes (action 1, step 5).

   Games: File 2 only.
   Versions: Japanese. */
void Dog_ChooseAfterHitF2(Thing *t) {
    s16 hp = t->hp;

    if (hp <= 0 || t->knockDown >= 1000) {
        if (hp < 0) {
            t->hp = 0; /* no health left */
        }
        if (t->act[1] == 2) {
            Dog_StartAction(t, 3, 3);
        } else {
            Dog_StartAction(t, 4, 3);
        }
    } else {
        if (t->targetDist > 300.0f) {
            Dog_StartAction(t, 1, 4);
        } else {
            Dog_ChooseNextAction(t);
        }
    }
}
