/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_move_f2.c */
/* Gamma hunter (type 23), File 2: moving about (action 1) and turning on the spot.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamma_hunter.h"
#include "game_enemies_gamma_hunter_types.h"
#include "regis_licker.h"

void GammaHunter_ChooseAction(Thing *t);

/* The gamma hunter's own fields, which thing.h does not have yet. */


void Actor_SetTrackRestartMarks(Thing *t);
s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);

/* Action 1, moving about: updates how interested the gamma hunter is in each player, then runs the step it is in.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x11);
    D_00718460[t->act[1]](t);
}

/* Action 1, step 2: turns on the spot to one side with a matching motion until its wait ends (then it idles) or it
   finds a target.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_TurnInPlaceStep(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (((GammaHunter *)t)->unk188 != 0) {
            if (t->act[3] != 0) {
                t->turnStep = gFrameStep * -0xB6;
                GammaHunter_PlayMotion(t, 9, 0.0f);
            } else {
                t->turnStep = gFrameStep * 0xB6;
                GammaHunter_PlayMotion(t, 0xA, 0.0f);
            }
        } else if (t->act[3] != 0) {
            t->turnStep = gFrameStep * -0xA3;
            GammaHunter_PlayMotion(t, 7, 0.0f);
        } else {
            t->turnStep = gFrameStep * 0xA3;
            GammaHunter_PlayMotion(t, 8, 0.0f);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        t->rot[1] += t->turnStep;
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            GammaHunter_StartMoving(t);
        } else if (Enemy_PickTarget(t, 250) != 0) {
            GammaHunter_ChooseAction(t);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}
