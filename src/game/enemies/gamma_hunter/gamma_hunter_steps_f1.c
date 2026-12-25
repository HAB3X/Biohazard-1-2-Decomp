/* FILE 1 ONLY | game > enemies > gamma hunter > gamma_hunter_steps_f1.c */
/* Gamma hunter (type 23): movement, grab attacks and death.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"


/* Action 1, moving about: updates how interested the gamma hunter is in each player, then runs the step it is in.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x11);
    D_006D6250[t->act[1]](t);
}

/* Action 4, step 5: dies: sets its health to 0, plays the fall, then lies still (action 4, step 3).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_DieStep(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        GammaHunter_PlayMotion(t, 0x30, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 3);
        }
        break;
    }
    GammaHunter_AlignToFloor(t, 0);
}

/* Action 4, step 8: dies as in step 5 but with the other fall motion (the one used in water), then lies still
   (action 4, step 6).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_DieInWaterStep(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        GammaHunter_PlayMotion(t, 0x33, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 6);
        }
        break;
    }
}
