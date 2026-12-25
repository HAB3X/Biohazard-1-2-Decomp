/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_move_f2.c */
/* Gamma hunter (type 23), File 2: moving about (action 1) and turning on the spot.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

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

/* Action 1, moving about: updates how interested the gamma hunter is in each player (sight range, view, a near range in
   unkBD0 where it senses players outside its view, and 0x11, passed on, not known yet), then runs the step it is in
   from D_00718460 (File 2's list of its moving steps; the list is at the top of gamma_hunter.c).
   Runs every frame it is in action 1; you see it wander, turn and chase.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x11);
    D_00718460[t->act[1]](t);
}

/* Action 1, step 2: the gamma hunter turns on the spot to the side picked at random (act[3]), until its wait ends (then
   it moves about again) or it spots a target with an interest of at least 250 (out of 8191; then it chooses an action).
   It turns 0xB6 (about 1 degree) a 60th of a second in its other way of moving (unk188 not 0: its own set of motions, 9
   / 0xA), else 0xA3 (motions 7 / 8). Angles: 0x10000 is a full turn.
   Runs every frame it is in action 1, step 2; you see it look around.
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
